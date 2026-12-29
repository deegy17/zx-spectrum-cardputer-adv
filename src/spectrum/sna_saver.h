#pragma once
#include <Arduino.h>
#include <SD.h>
#include <time.h>
#include "spectrum_mini.h"

class SNASaver {
public:
    static constexpr const char* SAVE_DIR = "/ZXgames/saves";
    static constexpr size_t SNA_HEADER_SIZE = 27;
    static constexpr size_t RAM_48K_SIZE = 49152;

    static void init() {
        if (!SD.exists("/ZXgames")) SD.mkdir("/ZXgames");
        if (!SD.exists(SAVE_DIR)) SD.mkdir(SAVE_DIR);
    }

    static void setCurrentGame(const String& fullPath) {
        if (fullPath.startsWith("saves/quicksave_")) return;
        int lastSlash = fullPath.lastIndexOf('/');
        String base = (lastSlash >= 0) ? fullPath.substring(lastSlash + 1) : fullPath;
        int lastDot = base.lastIndexOf('.');
        if (lastDot > 0) base = base.substring(0, lastDot);
        base.replace(" ", "_");
        currentGameName = base.length() > 0 ? base : "BASIC";
    }

    static String getQuickSaveRelPath(int slot) {
        char path[48];
        snprintf(path, sizeof(path), "saves/quicksave_%d.sna", slot);
        return String(path);
    }

    static String getQuickSaveFullPath(int slot) {
        char path[64];
        snprintf(path, sizeof(path), "%s/quicksave_%d.sna", SAVE_DIR, slot);
        return String(path);
    }

    static bool quickSaveExists(int slot) {
        return SD.exists(getQuickSaveFullPath(slot));
    }

    static bool quickSave(int slot, ZXSpectrum* spectrum) {
        if (!spectrum) return false;
        return writeSNA(getQuickSaveFullPath(slot).c_str(), spectrum);
    }

    static bool saveTimestamped(ZXSpectrum* spectrum, String& outFilename) {
        if (!spectrum) return false;
        String ts = getTimestampString();
        char path[128];
        snprintf(path, sizeof(path), "%s/%s_%s.sna", SAVE_DIR, currentGameName.c_str(), ts.c_str());
        outFilename = currentGameName + "_" + ts + ".sna";
        return writeSNA(path, spectrum);
    }

private:
    static inline String currentGameName = "BASIC";

    static String getTimestampString() {
        time_t now;
        time(&now);
        struct tm timeinfo;
        localtime_r(&now, &timeinfo);
        char buf[24];
        if (timeinfo.tm_year >= (2024 - 1900)) {
            strftime(buf, sizeof(buf), "%Y%m%d_%H%M%S", &timeinfo);
        } else {
            uint32_t sec = millis() / 1000;
            snprintf(buf, sizeof(buf), "T%02lu%02lu%02lu", (sec / 3600) % 100, (sec % 3600) / 60, sec % 60);
        }
        return String(buf);
    }

    static bool writeSNA(const char* filepath, ZXSpectrum* spectrum) {
        init();
        File f = SD.open(filepath, FILE_WRITE);
        if (!f) return false;

        Z80Regs* regs = spectrum->z80Regs;
        uint8_t* ram48k = spectrum->mem.getRamData();
        uint16_t sp = regs->SP.W;
        uint16_t pc = regs->PC.W;

        bool pushed = false;
        uint8_t origL = 0, origH = 0;
        if (sp >= 0x4002) {
            sp -= 2;
            uint16_t off = sp - 0x4000;
            origL = ram48k[off];
            origH = ram48k[off + 1];
            ram48k[off]     = pc & 0xFF;
            ram48k[off + 1] = (pc >> 8) & 0xFF;
            pushed = true;
        }

        uint8_t hdr[SNA_HEADER_SIZE] = {0};
        hdr[0] = regs->I;
        hdr[1] = regs->HLs.B.l; hdr[2] = regs->HLs.B.h;
        hdr[3] = regs->DEs.B.l; hdr[4] = regs->DEs.B.h;
        hdr[5] = regs->BCs.B.l; hdr[6] = regs->BCs.B.h;
        hdr[7] = regs->AFs.B.l; hdr[8] = regs->AFs.B.h;
        hdr[9] = regs->HL.B.l;  hdr[10] = regs->HL.B.h;
        hdr[11] = regs->DE.B.l; hdr[12] = regs->DE.B.h;
        hdr[13] = regs->BC.B.l; hdr[14] = regs->BC.B.h;
        hdr[15] = regs->IY.B.l; hdr[16] = regs->IY.B.h;
        hdr[17] = regs->IX.B.l; hdr[18] = regs->IX.B.h;
        hdr[19] = (regs->IFF2 ? 0x04 : 0x00);
        hdr[20] = regs->R.W & 0xFF;
        hdr[21] = regs->AF.B.l; hdr[22] = regs->AF.B.h;
        hdr[23] = sp & 0xFF;    hdr[24] = (sp >> 8) & 0xFF;
        hdr[25] = regs->IM;
        hdr[26] = spectrum->borderColor & 0x07;

        size_t wH = f.write(hdr, SNA_HEADER_SIZE);
        size_t wR = f.write(ram48k, RAM_48K_SIZE);
        f.close();

        if (pushed) {
            uint16_t off = sp - 0x4000;
            ram48k[off] = origL;
            ram48k[off + 1] = origH;
        }
        return (wH == SNA_HEADER_SIZE) && (wR == RAM_48K_SIZE);
    }
};
