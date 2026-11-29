// SPDX-License-Identifier: GPL-3.0-or-later

#include <cassert>
#include "mesia/mmc3.hpp"
#include "mesia/exceptions.hpp"

namespace mesia {
    uint8_t Mmc3::get_bank_data_mask(uint8_t _bankSelect) {
        uint8_t mask;
        switch(_bankSelect) {
            case 0:
            case 1:
                mask = 0xFE; // For CHR banks, only the upper 7 bits are used
                break;
            case 6:
            case 7:
                mask = 0x3F; // For PRG banks, the 2 upper bits are unused
                break;
            default:
                mask = 0xFF; // For other registers, all 8 bits are used
        }
        return mask;
    }

    void Mmc3::set_prg_bank_offsets(const struct Mmc3::BankControl& _bankControl, std::array<uint16_t, 4>& _prgBankOffsets) {
        // Set the PRG bank offsets based on the bank select and value
        switch(bankControl.prgBankMode) {
            case false:
                _prgBankOffsets[0] = _bankControl.registers[6] * 0x2000; // Points to R6 bank
                _prgBankOffsets[2] = static_cast<uint16_t>(30 * 0x2000); // Points to (-2) bank
                break;
            case true:
                _prgBankOffsets[0] = static_cast<uint16_t>(30 * 0x2000); // Points to (-2) bank
                _prgBankOffsets[2] = _bankControl.registers[6] * 0x2000; // Points to R6 bank
                break;
        }
        _prgBankOffsets[1] = _bankControl.registers[7] * 0x2000; // Points to R7 bank
        _prgBankOffsets[3] = static_cast<uint16_t>(31 * 0x2000); // Points to (-1) bank
    }

    void Mmc3::set_chr_bank_offsets(const struct Mmc3::BankControl& _bankControl, std::array<uint16_t, 6>& _chrBankOffsets) {
        std::array<uint16_t, 6> register_bank_size = {0x800, 0x800, 0x400, 0x400, 0x400, 0x400};
        std::array<uint16_t, 6> register_order = _bankControl.chrA12Inversion ? std::array<uint16_t, 6>{2, 3, 4, 5, 0, 1} : std::array<uint16_t, 6>{0, 1, 2, 3, 4, 5};
        for (const auto& i : register_order) {
            _chrBankOffsets[i] = _bankControl.registers[i] * register_bank_size[i];
        }
    }

    void Mmc3::update_bank_offsets(const struct Mmc3::BankControl& _bankControl, std::array<uint16_t, 4>& _prgBankOffsets, std::array<uint16_t, 6>& _chrBankOffsets) {
        set_prg_bank_offsets(_bankControl, _prgBankOffsets);
        set_chr_bank_offsets(_bankControl, _chrBankOffsets);
    }

    void Mmc3::write(uint16_t address, uint8_t value) {
        // Implement the write logic for MMC3 here
        uint16_t registerAddress = address & 0xE001; // Mask to get the relevant register address
        switch(registerAddress) {
            case 0x8000:
                // Handle bank select register
                bankControl.bankSelect = value & 0x07;
                bankControl.prgBankMode = (value & 0x40) != 0;
                bankControl.chrA12Inversion = (value & 0x80) != 0;
                break;
            case 0x8001:
                // Handle bank data register
                bankControl.registers[bankControl.bankSelect] = value & get_bank_data_mask(bankControl.bankSelect);
                break;
            case 0xA000:
                // Handle mirroring control register
                horizontalMirroring = (value & 0x01) != 0; // Bit 0 determines mirroring mode
                break;
            case 0xA001:
                // Handle PRG RAM protect register
                prgRamEnabled = (value & 0x80) != 0; // Bit 7 enables/disables PRG RAM
                prgRamWriteProtected = (value & 0x40) != 0; // Bit 6 write protection
                break;
            case 0xC000:
                // Handle IRQ latch register
                irq.latch = value;
                break;
            case 0xC001:
                // Handle IRQ reload register
                irq.reload = true;
                break;
            case 0xE000:
                // Handle IRQ disable register
                irq.enabled = false;
                break;
            case 0xE001:
                // Handle IRQ enable register
                irq.enabled = true;
                break;
            default:
                assert(false && "Invalid MMC3 register address");
        }

    }

    uint8_t Mmc3::read_prg([[maybe_unused]] uint16_t cpu_address) const {
        // Implement the read logic for PRG ROM here
        throw NotImplementedException(__func__);
    }

    uint8_t Mmc3::read_chr([[maybe_unused]] uint16_t ppu_address) const {
        // Implement the read logic for CHR ROM here
        throw NotImplementedException(__func__);
    }
} // namespace mesia
