# code: instructions added or missing, calls and flow are equal

Conditional moves: flow.md. Constants in and out of loops: loops.md. Packets and 128 bits: packets.md.

## Something is loaded again, or not

- A single pointer in a local is stored to the stack and loaded again after each call, though nobody takes its address -> a small class around the pointer with a destructor of its own, `~cFoo() {}`
  (a type with a destructor never lives in a register). Without the destructor the frame is 0x10 too small. Example: `cMeshData`, `cMeshPart` in `mesh.h`.
- A member is loaded again after a store in the game, ours keeps it -> the store or load goes through a reference or pointer: `flagOn(work->m_Flag, bit)`, `setAdr(m_Data, x)`, an inline getter with `u8 *p`.
- A member is loaded again behind an `if` though nothing could have changed it, ours keeps the value of the tests before -> a block of `cse` ended there: the lines in front stand in an inline function (`do { } while (0);` as a test shows it).
  Two `|=` on one flag word that load the pointer twice are two calls of such an inline.
- **A stack local is loaded again after a store -> an expression or the local was passed to an inline function by reference**: `const f32 &`, `T &out`. Without the reference the compiler keeps the register.
- A member keeps its register over a branch where ours loads it again -> a local: `u8 no = m_No;`. The last use through the member if the game loads it there again.
- A byte is read again right after its test -> an inline member does the test; or an empty `case 1: break;` in the `switch` in front.
- `bnez; andi v0,v1,3` with the member still in its register behind an `if`, ours loads it -> the `if` ends with an inner `if`.
- `lw v0; jr ra; nop`, ours loads in the slot; one variable loaded twice in a statement -> `volatile`.
- `lhu` and `lh` of the same global -> one side reads it as another type (a union or a cast of the address).
- A static read again after a store into a member -> `u32 &num = s_Num;` at the top.
- One `lw` of a stack parameter too many behind a store -> the parameter is `T *const p`.
- The same table entry is loaded twice, its address computed again -> a `return` stood between: `if (list[no] == 0xFF) return &none; return at(list[no]);`.
- A member is loaded once for several uses -> a local for these uses.

## Constants

- Two registers for one constant, ours one -> one of them is not a literal: the result of `m_Step++`, a calculated value (`fbw = (w + 63) / 64;`), a store through an `int` variable, or two locals of the same value
  (`int height = 8; int width = 8;`). `int` member first, then the narrow one, gives one register: `m_Attack = 1; m_Rno = 1;`.
- A small constant is loaded anew (`li v1,1; sb v1`) where ours uses an earlier register, or the other way round -> anew = a setter with a `u8` / `s8` parameter, shared = a plain assignment.
- `x > 47` as `li 47; slt` -> a local of the type of x: `int limit = 47;`. `slti v0,v1,1; bnel` where ours has `blez` -> `int min = 1;` at the top.
- A constant stays in a saved register across calls and the sum ends in it -> the variable starts with it: `u32 r = 0x3f800000; r += rnd();`.
- A long chain `f(a) == 1 || f(b) == 1 || ..` where `li v1,1` is built anew -> one `if (f(x) == 1) { return 1; }` per test.
- `mtc1 $zero,$f20` in front of a call and used later -> `f32 len = 0.0f;` set before the call and set again later. `mtc1 $zero,$f21` where ours copies an equal constant -> a label stood between.
- A zero stored with `swc1` at two places, ours `sw $zero` twice -> `v[0] = v[2] = 0.0f;`.
- A constant is loaded and nothing reads it -> an `if` on it with the same statement in both arms: `if (kind == 11) n++; else n++;`.
- `lui; ori; and` for `flag &= ~0x20`, the game `addiu -0x21; and` -> the word is an `int`, not a `u32`.
- `andi v,0x800; sltiu v,1; beq v,1` -> an inline with the flag as parameter compared with `true`: `isOff(p, bit) == true`.

## Widths and signs

- `andi x,v,0xff` before a shift or mask -> an inline with a `u8` parameter; in front of a call for an argument that is 0 or 1 -> the variable is an `int`, not `bool` or `u8`.
- `andi x,v,0xff` where ours has a plain move -> `u8 x = 0; x |= test ? A : B;`.
- A missing `andi` on a `u16`, `beql; addiu v1,v0,0x101` -> `union { u16 all; struct { u8 lo, hi; } part; }`.
- `andi v0,v1,0xFFFF; andi v0,v0,0xF` for an `s16` counter -> `(u16)m_Timer % 16 == 0`.
- `lb; negu; sll 24; sra 24` where ours loads with `lbu` -> `x * -1`, not `-x`. `lb; sll 24` -> an `int` variable, then an `s8` one from it.
- `mov.s x,lim; sub.s x,x,y` where ours folds a negation -> `-1.0f * max - y`.
- `return p->isX();` of a `bool` inline gives `dsll32; dsra32`, the plain test -> `return p->isX() != false;`.
- `lbu 1(p); andi 1` for bit 0x100 of a word -> `u8 keep = (m_Flag & 0x100) >> 8;`. `ld` of 8 bytes and a wide mask for a few bits -> the bits are asked one by one with `||`.
- `ld` of an `int` pair for a test of two far bits -> two tests, `!(flag & A) && !(flag & B)`.
- A setter copies its value first (`mov.s $f0,$f12` or `andi v0,a1,0xffff`, store from the copy) -> it returns it: `f32 set(f32 a) { return m_Z = a; }`.
- `lwu` and a compare in 64 bits -> the word in a `u64` first.

## Sums and addresses

- `daddu v0,v1; addiu v1,v0,230` behind a branch, ours a `movn` -> two steps, the constant first: `time = 230; time += frame;`.
- `sll a,1; addiu b,a,1; sll; sll` for `tbl[no * 2]`, `tbl[no * 2 + 1]`, ours `sll 3; ori 4` -> the index is a `u8` / `u16`: `u8 idx = rnd() % 3 * 2;`.
- `sll v0,step,2; ori v0,v0,2` or `sp + (no * 8 | 4)` for the second of a pair -> a flat table: `tbl[no * 2 + 1]`, not `tbl[no][1]`.
- `addiu 0x50; addiu 0xFE` stay apart -> the first comes from a product: `(n * 2 + 10) * 8`.
- `addiu -0x10; subu; srl 4` -> a variable for the last address and an unsigned size.
- A sum or product is copied and the copy goes on -> it stands twice, once in a 16-bit local: `s16 row = y * 8; pos = y * 8 + 258; no = x + row;`.
- `this + offset` made first and the index added, for several members of `list[no]` -> `list[no].member` at every place, no pointer. The other way (`addiu type,3` before `mult`) -> the element through a pointer.
- `(a * row + this) + b * size` for `tbl[a][b].x` -> the element has accessors, `tbl[a][b].getX()`; their return type counts. `(index + base) + offset` against `index + (base + offset)` -> plain member against
  a cast of the member's address.
- `idx * 4 + type * 52` first and the pointer last -> the pointer points to the structure that holds the array: `skill->tbl[type].power[idx]`.
- `addiu s3,this,N` at the start though used once at the end, or `addiu s0,s1,0x320; lhu 0x1E(s0)` -> a local pointer at the top, `cSub *sub = &m_Sub;`, or an inline member function of the member object.
- `addiu s1,this,offset` in front of the test of an inline setter -> the setter takes the object by pointer and an index as parameter.
- `daddu $v0,$a0,$zero` and all stores through it, or `daddu s2,s1` with both used -> `cFoo *self = this;`, used in some places.
- A global's `lui` in front of a branch and `addiu` in both arms -> the address was taken in front of the `if` in a pointer that the calls do not use.
- The address of a global is made anew at every use, ours keeps it -> a local pointer for the whole function that finds no register (regs.md).
- A pointer is copied (`daddu s4,a1`) and the loop goes on with the old one -> two locals, the first reused later for something else.
- Behind an `if` the game holds an address a second time -> the `if` stood behind the end of a loop, or both arms set the copy: `if (top) { ..; top = last; } else { top = obj; }`.
- `org = x;` and the copy is used from there on, ours has the first everywhere -> the source is set again in between: `x = 0; .. x |= a;`.
- `fmul` / `mult` with a constant first -> the variable starts as the constant: `f32 x = SCREEN_X; x *= a * b;`.

## Copies

- `ldl/ldr/sdl/sdr` = a struct aligned to 4, `ld/sd` = 8, `lq/sq` = 16 or a struct with such a member; `lwl/lwr` = bytes. `memcpy` with pointers to aligned types gives another picture than `=`.
- A loop `li 3 .. lwc1; swc1; addiu -1; bne -1` for four floats -> array assignment, `VEC a; a = pos;` (this compiler allows it). A matrix: `Mtx m; m = obj->m_Mat;` = two loops.
- `strcpy` with `ldl/ldr; lw; lb` -> the destination is a pointer to a structure of words: `strcpy((char *)p, "..")`.
- Two floats by `ldl/ldr` -> a struct of two floats is copied.
- A struct is written with `sd` but copied unaligned -> its members are two words (bit fields, alignment 4), written through `*(u64 *)&member`.
- A member object with a constructor is filled through a saved pointer, the game goes through `$sp` -> its constructor calls an inline function in its middle: write that one's body out.
- A vector is filled in the wrong order and copied -> `cVec v = { 0.0f, ang, 0.0f, 1.0f };`.
- A local vector `{0,0,0,0}` lies on the stack and is loaded again for a later copy -> the copies are in an inline method that takes `const cVec &`.
- `memset(&x, 0, 16)` as a call where ours is `por; sq` -> calls.md.

## Division

- `nop; nop` in front of `div.s`, `sqrt.s`, `div` in the middle of a block -> a statement begins there: `x = a * PI; x /= 127.0f;`. One `nop`: the division is the second instruction of its line. None, but the game has them: a local or an inline function of its own is missing. Main only (`-g`).
- `beql x,zero; break 7` without a `div` -> the division was worked out: `n = 2560 / (w * 64)` with `w` just set.
- One `beql x,zero; break 7`, but earlier in the block than ours (one step of priority) and the registers around it shifted -> **two** divisions by x (`/` and `%`, or any two): the compiler
  prints no second test when it depends on the first. x must be used behind both (the product), else the second test lengthens the life of its neighbours (`cVram::sendImage`).
- `mult $0,a,b; mflo` in place of `mult d,a,b` -> the product was joined with a second insn by the combine pass: it stands in both arms of an `if`, or again in one, and that `if` is gone.
- Order of the test against the load: order.md.
- **`index << 2` (or another small expression of a variable) is computed again though it was computed before, ours keeps it in a saved register** -> somewhere the variable goes to an inline function by reference
  (`inline bool isNoHand(const int &hand)`): each use then has its own copy, and the pass that joins equal expressions misses it (`cEm00::createBomb`).
- **An address on the stack is set in front of a call, ours sets it behind the call, in front of the next branch** -> the call and all behind it stand in an `if` whose condition is a constant that was set several branches earlier (`cEm00::Move`).
- A `static` number is loaded again after a store to a member, or stored in front of a load of a member -> `static f32 s_X; inline f32 &X() { return s_X; }` in the file. A struct around it does it too, but lies on 8 bytes.
- The address of a matrix or vector on the stack is made anew for a call (`addiu a0,sp,0x10`), ours keeps it in a saved register, or the other way round -> `sceVu0...(view.m)` / `pos.v` gives the address directly, `sceVu0...(view)` goes through the conversion of the class and keeps it.
  Also the direction of a counting loop hangs on it (`update` of `cCollisionSolidBox`: `.v` counts down). Choose for each call: `cModel::makeTag` 82 -> 97%.
- "Next number, back to 0 at the end": `no += add; if (no >= MAX) no -= MAX; return no;` gives `addiu; slti; movz`, `return no < MAX ? no : no - MAX;` gives `movn`. A step written out in the loop (`no++; if ..`) and one through that inline
  function differ too: `movz` on the variable itself against `movn` (`SlotReel2::move`, 41% -> matches).
- `sltu v0,0,v0; daddu a1,v0; xori v0,1; and` : flags tested as `a & !b & c`, each kept as 0 or 1 and copied for the next `else if` -> a `bool` inline that calls another `bool` inline
  (`ckRoomFlag(no) { return bitCk(&.., no); }`); one level only, or `&&`, gives other code (r301 `R301Init`, 92% to a match).
- One number in a register in front of a loop over the enemies (`xor` in place of `xori`) -> `isSameKind(em->field_0x564, OBJ_ID_EM01)`, an inline comparison with `const int &` (r607 `getEmNum`).

- **A value 0 is stored on the stack (`sw $zero, x($sp)`) or set and never read; the address of an object is in a register though only one member is read:** a variable set to the same constant in both arms of an `if` on another member
  (`if (p->m_Field) { half = 0; } else { half = 0; }`), used further down in a sum. The place of the use shows only in the order of the instructions there: try every sum (`drawDepthBlur`).
- **`lh; sll 16; sra 16` where `lh` would do, one `sra` more at each use:** the number is read through an inline getter that returns `s16`, at each use (`getPatNum()`, `espBase::stepColor`); a plain member, a local or a parameter gives `lh` alone.
- `sltiu; daddu` (a copy of a truth value, no `andi 0xff`) behind a first test -> an inline `bool` function with `return a == b && c == d;` (`isLevelSet`, `src/cBgm.cpp`).
