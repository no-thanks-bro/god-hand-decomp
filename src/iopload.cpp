/* The start of the hardware: the other processor (IOP) with its modules, the controllers, the disc, the sound. */
#include <new>
#include "Sys.h"
#include "cDvd.h"
#include "cMc.h"
#include "cMovie.h"
#include "cSnd.h"
#include "ctype.h"
#include "libcdvd.h"
#include "libdma.h"
#include "libgraph.h"
#include "memory.h"
#include "pad.h"
#include "sif.h"
#include "sifrpc.h"
#include "stdio.h"
#include "string.h"
#include "include_asm.h"

extern "C" void exit(int code);
extern "C" void resetVif0(); /* GUESS: the name; also the vector unit VU0 */

classPAD_WORK g_ps2;

void classPAD_WORK::systemInit() {
    rebootIop();
    loadModules();
}

void classPAD_WORK::rebootIop() {
    sceSifInitRpc(0);
    while (!sceCdInit(SCECdINIT)) {
    }
    while (!sceSifRebootIop("cdrom0:\\MODULES\\IOPRP310.IMG;1")) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    while (!sceCdInit(SCECdINIT)) {
    }
    sceFsReset();
    sceCdMmode(SCECdDVD);
    sceSifLoadFileReset();
    if (sceSifInitIopHeap()) {
        printf("Error:sceSifInitIopHeap Error\n");
        exit(-1);
    }
}

void classPAD_WORK::loadModules() {
    loadIrxFile();
    while (loadModule("cdrom0:\\MODULES\\SIO2MAN.IRX;1", 0, 0) < 0) {
    }
    while (loadModule("cdrom0:\\MODULES\\PADMAN.IRX;1", 0, 0) < 0) {
    }
    sceDmaReset(1);
    resetVif0();
    sceGsResetPath();
    if (Sys.isType578()) {
        sceGsResetGraph(0, 1, 3, 0);
    } else {
        sceGsResetGraph(0, 1, 2, 0);
    }
    sceGsSyncV(0);
    Dvd.Init();
    Snd.Init();
    Movie.Init();
    Mc.LoadIrx();
    init();
    freeIrxFile();
}

void classPAD_WORK::update() {
    if (!Dvd.IsDiscError()) {
        move();
    }
}

int classPAD_WORK::loadModule(const char *name, int argLen, const char *arg) {
    if (m_pIrx) {
        char *pName = strrchr(name, '/');
        if (!pName) {
            pName = strrchr(name, '\\');
        }
        if (!pName) {
            pName = (char *)name;
        } else {
            pName++;
        }
        IRX_FILE::ENTRY *pEntry = m_pIrx->m_Entry;
        for (int i = 0; i < m_pIrx->m_Num; i++, pEntry++) {
            int j;
            for (j = 0; pName[j] && pName[j] != ';'; j++) {
                pName[j] = tolower(pName[j]);
            }
            pName[j] = 0;
            for (j = 0; pEntry->m_Name[j]; j++) {
                pEntry->m_Name[j] = tolower(pEntry->m_Name[j]);
            }
            if (strcmp(pName, pEntry->m_Name) == 0) {
                u8 *pData = (u8 *)m_pIrx + pEntry->m_Offset;
                void *pIop = sceSifAllocIopHeap(pEntry->m_Size);
                if (!pIop) {
                    printf("iopload.cpp : sceSifAllocIopHeap Faild!\n");
                    break;
                }
                sceSifDmaData dma;
                dma.data = (u32)pData;
                dma.addr = (u32)pIop;
                dma.size = pEntry->m_Size;
                dma.mode = 0;
                u32 id = sceSifSetDma(&dma, 1);
                while (sceSifDmaStat(id) < 0) {
                }
                return sceSifLoadModuleBuffer(pIop, argLen, arg);
            }
        }
    }
    return sceSifLoadModule(name, argLen, arg);
}

void classPAD_WORK::loadIrxFile() {
    sceCdRMode mode;
    sceCdlFILE file;

    memset(&mode, 0, sizeof(mode));
    mode.spindlctrl = SCECdSpinNom;
    sceCdSearchFile(&file, "\\MODULES\\IRX.IMS;1");
    u32 sectors = (file.size + 2047) / 2048;
    m_pIrx = (IRX_FILE *)_MemoryAlloc(sectors * 2048, 64, *DefalutHeap());
    sceCdRead(file.lsn, sectors, m_pIrx, &mode);
    sceCdSync(0);
}

void classPAD_WORK::freeIrxFile() {
    if (m_pIrx) {
        cHeap::owner(m_pIrx)->free(m_pIrx);
    }
}
