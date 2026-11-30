// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once
#include <array>
#include "cartridge.hpp"

namespace mesia {
    class Mmc3 {
        public:
            explicit Mmc3(const Cartridge& _cartridge) :
                cartridge(_cartridge),
                bankControl(),
                prgBankOffsets{},
                chrBankOffsets{},
                irq(),
                horizontalMirroring(false),
                prgRamEnabled(false),
                prgRamWriteProtected(false) {
                    update_bank_offsets(bankControl, prgBankOffsets, chrBankOffsets);
                };
            ~Mmc3() = default;
            void write(uint16_t address, uint8_t value);
            uint8_t read_prg(uint16_t cpu_address) const;
            uint8_t read_chr(uint16_t ppu_address) const;
        private:
            // Define a struct to represent the control registers at 0x8000 and 0x8001
            struct BankControl {
                uint8_t bankSelect;   /* Only the lower 3 bits are used
                                         000: R0: Select 2 KiB CHR bank at PPU $0000-$07FF (or $1000-$17FF)
                                         001: R1: Select 2 KiB CHR bank at PPU $0800-$0FFF (or $1800-$1FFF)
                                         010: R2: Select 1 KiB CHR bank at PPU $1000-$13FF (or $0000-$03FF)
                                         011: R3: Select 1 KiB CHR bank at PPU $1400-$17FF (or $0400-$07FF)
                                         100: R4: Select 1 KiB CHR bank at PPU $1800-$1BFF (or $0800-$0BFF)
                                         101: R5: Select 1 KiB CHR bank at PPU $1C00-$1FFF (or $0C00-$0FFF)
                                         110: R6: Select 8 KiB PRG ROM bank at $8000-$9FFF (or $C000-$DFFF)
                                         111: R7: Select 8 KiB PRG ROM bank at $A000-$BFFF */
                bool prgBankMode;     /* Bit 6 determines PRG bank mode
                                         0: indicates $8000 = R6, $A000 = R7, $C000 = -2, $E000 = -1
                                         1: indicates $8000 = -2, $A000 = R7, $C000 = R6, $E000 = -1 */
                bool chrA12Inversion; /* Bit 7 determines CHR A12 inversion
                                         0: two 2 KiB banks at $0000-$0FFF, four 1 KiB banks at $1000-$1FFF
                                         1: two 2 KiB banks at $1000-$1FFF, four 1 KiB banks at $0000-$0FFF */
                std::array<uint8_t, 8> registers;
            };

            struct Irq {
                uint8_t latch;
                uint8_t counter;
                bool reload;
                bool enabled;
            };

            const Cartridge& cartridge;
            BankControl bankControl; // Control registers for MMC3
            std::array<uint32_t, 4> prgBankOffsets; /* Bank Offsets for the selected PRG banks
                                                    (index * 0x2000 = address offset)
                                                    prgBankOffsets[0] = $8000-$9FFF
                                                    prgBankOffsets[1] = $A000-$BFFF
                                                    prgBankOffsets[2] = $C000-$DFFF
                                                    prgBankOffsets[3] = $E000-$FFFF */
            std::array<uint32_t, 6> chrBankOffsets; /* Offsets for the selected CHR banks
                                                    (offset is not fixed size due to 1kb and 2kb banks)
                                                    CHR Map Mode 0: (A12 inversion = 0)
                                                        chrBankOffsets[0] = $0000-$07FF
                                                        chrBankOffsets[1] = $0800-$0FFF
                                                        chrBankOffsets[2] = $1000-$13FF
                                                        chrBankOffsets[3] = $1400-$17FF
                                                        chrBankOffsets[4] = $1800-$1BFF
                                                        chrBankOffsets[5] = $1C00-$1FFF
                                                    CHR Map Mode 1: (A12 inversion = 1)
                                                        chrBankOffsets[0] = $0000-$03FF
                                                        chrBankOffsets[1] = $0400-$07FF
                                                        chrBankOffsets[2] = $0800-$0BFF
                                                        chrBankOffsets[3] = $0C00-$0FFF
                                                        chrBankOffsets[4] = $1000-$17FF
                                                        chrBankOffsets[5] = $1800-$1FFF */
            Irq irq; // IRQ control for MMC3
            bool horizontalMirroring; // Mirroring mode (horizontal or vertical)
            bool prgRamEnabled; // PRG RAM enable/disable flag
            bool prgRamWriteProtected; // PRG RAM write protection flag

            // Add methods and members for MMC3 functionality here
            uint8_t get_bank_data_mask(uint8_t _bankSelect);
            void set_prg_bank_offsets(const struct Mmc3::BankControl& _bankControl, std::array<uint32_t, 4>& _prgBankOffsets);
            void set_chr_bank_offsets(const struct Mmc3::BankControl& _bankControl, std::array<uint32_t, 6>& _chrBankOffsets);
            void update_bank_offsets(const struct Mmc3::BankControl& _bankControl, std::array<uint32_t, 4>& _prgBankOffsets, std::array<uint32_t, 6>& _chrBankOffsets);
    };
} // namespace mesia
