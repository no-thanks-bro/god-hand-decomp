# HideModelMgr

- Complete. `move` needed the two tests of a flag as small `bool` functions (`isHideObj`, `isHideOm`) and nothing else: they change the size of the table of `gcse` and with it the order of the spilled addresses.
- `isGameObj(*ppObj)` with the pointer read again for the cast behind it: `cGameObj *pObj = (cGameObj *)*ppObj;` inside the `if` gives the copy of the pointer in front of the tests of the id.
