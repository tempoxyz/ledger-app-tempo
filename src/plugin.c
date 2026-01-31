/*******************************************************************************
 *   Tempo Ledger Plugin
 *   (c) 2026 Tempo
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 ********************************************************************************/

#include <stdint.h>
#include "plugin.h"

// Map selector names to their 4-byte values
const uint32_t SELECTORS[SELECTOR_COUNT] = {SELECTORS_LIST(TO_VALUE)};

// Known TIP-20 token addresses and their symbols
// Format: { address_bytes[20], symbol, decimals }
typedef struct {
    uint8_t address[ADDRESS_LENGTH];
    char symbol[MAX_TICKER_LEN];
    uint8_t decimals;
} known_token_t;

// pathUSD - the primary stablecoin on Tempo
static const uint8_t PATHUSD_ADDR[ADDRESS_LENGTH] = {
    0x20, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

// Look up known TIP-20 tokens
bool lookup_tip20_token(const uint8_t *address, char *symbol, uint8_t *decimals) {
    // Check if it's pathUSD
    if (memcmp(address, PATHUSD_ADDR, ADDRESS_LENGTH) == 0) {
        strlcpy(symbol, "pathUSD", MAX_TICKER_LEN);
        *decimals = TIP20_DECIMALS;
        return true;
    }
    
    // For other TIP-20 tokens (0x20c0... prefix), use generic label
    if (is_tip20_address(address)) {
        strlcpy(symbol, "TIP-20", MAX_TICKER_LEN);
        *decimals = TIP20_DECIMALS;
        return true;
    }
    
    return false;
}
