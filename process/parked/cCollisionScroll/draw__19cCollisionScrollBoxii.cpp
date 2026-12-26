/* 82.42%, ours 437, original 438.
   Next: as draw of the board; the switch and the array first. */
void cCollisionScrollBox::draw(int mode, int style) {
    for (u32 i = 0; i < FACE_NUM; i++) {
        cVec line[5];
        line[0] = m_Corner[s_BoxFace[i][0]];
        line[1] = m_Corner[s_BoxFace[i][1]];
        line[2] = m_Corner[s_BoxFace[i][2]];
        line[3] = m_Corner[s_BoxFace[i][3]];
        line[4] = m_Corner[s_BoxFace[i][0]];
        cVec face[4];
        face[0] = m_Corner[s_BoxFace[i][0]];
        face[1] = m_Corner[s_BoxFace[i][3]];
        face[2] = m_Corner[s_BoxFace[i][1]];
        face[3] = m_Corner[s_BoxFace[i][2]];
        switch (mode) {
        case DRAW_KIND:
            if (m_Attr[i].m_Kind & AK_HIT_INFO::KIND_WALL) {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x80FF0000, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x20FF0000);
                }
            } else if (m_Attr[i].m_Kind & AK_HIT_INFO::KIND_FLOOR) {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x20FFFFFF);
                }
            } else if (m_Attr[i].m_Kind & AK_HIT_INFO::KIND_CEILING) {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x8000FFFF, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x2000FFFF);
                }
            } else {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x80808080, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x20808080);
                }
            }
            break;
        case DRAW_MATERIAL:
            if (style == DRAW_LINE) {
                u32 color;
                switch (m_Attr[i].m_Material) {
                case AK_HIT_INFO::MATERIAL_SAND:
                    color = 0x8000FFFF;
                    break;
                case AK_HIT_INFO::MATERIAL_WOOD:
                    color = 0x80FF0000;
                    break;
                case AK_HIT_INFO::MATERIAL_IRON:
                    color = 0x80808080;
                    break;
                case AK_HIT_INFO::MATERIAL_STONE_TILE:
                    color = 0x8000FF00;
                    break;
                case AK_HIT_INFO::MATERIAL_ROCK:
                    color = 0x80FFFFFF;
                    break;
                case AK_HIT_INFO::MATERIAL_NONE:
                case AK_HIT_INFO::MATERIAL_CARPET:
                case AK_HIT_INFO::MATERIAL_WATER:
                case AK_HIT_INFO::MATERIAL_PLANT:
                case AK_HIT_INFO::MATERIAL_DESERT:
                default:
                    color = 0x800000FF;
                    break;
                }
                Draw_Line2(line, 5, color, true);
            } else if (style == DRAW_FILL) {
                u32 color;
                switch (m_Attr[i].m_Material) {
                case AK_HIT_INFO::MATERIAL_SAND:
                    color = 0x2000FFFF;
                    break;
                case AK_HIT_INFO::MATERIAL_WOOD:
                    color = 0x20FF0000;
                    break;
                case AK_HIT_INFO::MATERIAL_IRON:
                    color = 0x20808080;
                    break;
                case AK_HIT_INFO::MATERIAL_STONE_TILE:
                    color = 0x2000FF00;
                    break;
                case AK_HIT_INFO::MATERIAL_ROCK:
                    color = 0x20FFFFFF;
                    break;
                case AK_HIT_INFO::MATERIAL_NONE:
                case AK_HIT_INFO::MATERIAL_CARPET:
                case AK_HIT_INFO::MATERIAL_WATER:
                case AK_HIT_INFO::MATERIAL_PLANT:
                case AK_HIT_INFO::MATERIAL_DESERT:
                default:
                    color = 0x200000FF;
                    break;
                }
                Draw_Line2(line, 5, 0x80FFFFFF, true);
                drawFace(face, true, color);
            }
            break;
        case DRAW_FLAG_0 ... DRAW_FLAG_MAX: {
            u32 bit[32] = {
                0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
                0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
                0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
                0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000
            };
            if (m_Attr[i].m_Flag & bit[mode - DRAW_FLAG_0]) {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x20FFFFFF);
                }
            } else {
                if (style == DRAW_LINE) {
                    Draw_Line2(line, 5, 0x800000FF, true);
                } else if (style == DRAW_FILL) {
                    Draw_Line2(line, 5, 0x80FFFFFF, true);
                    drawFace(face, true, 0x200000FF);
                }
            }
            break;
        }
        }
    }
}
