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

#pragma once

#include <string.h>
#include "eth_plugin_interface.h"

// Tempo Chain ID
#define TEMPO_CHAIN_ID 98985

// Tempo System Contract Addresses
#define TIP20_FACTORY_ADDRESS   "0x20fc000000000000000000000000000000000000"
#define PATHUSD_ADDRESS         "0x20c0000000000000000000000000000000000000"
#define TIP403_REGISTRY_ADDRESS "0x403c000000000000000000000000000000000000"
#define FEE_MANAGER_ADDRESS     "0xfeec000000000000000000000000000000000000"
#define STABLECOIN_DEX_ADDRESS  "0xdec0000000000000000000000000000000000000"
#define ACCOUNT_KEYCHAIN_ADDRESS "0xAAAAAAAA00000000000000000000000000000000"
#define NONCE_MANAGER_ADDRESS   "0x9099000000000000000000000000000000000000"

// TIP-20 Token Address Prefix (0x20c0...)
#define TIP20_ADDRESS_PREFIX    0x20c0

// Maximum memo length for display
#define MAX_MEMO_DISPLAY_LEN 32

// All Tempo selectors
// TIP-20 Token Functions
#define SELECTOR_TRANSFER           0xa9059cbb  // transfer(address,uint256)
#define SELECTOR_TRANSFER_FROM      0x23b872dd  // transferFrom(address,address,uint256)
#define SELECTOR_TRANSFER_MEMO      0x12514bba  // transferWithMemo(address,uint256,bytes32)
#define SELECTOR_TRANSFER_FROM_MEMO 0x6b3c8b2a  // transferFromWithMemo(address,address,uint256,bytes32)
#define SELECTOR_APPROVE            0x095ea7b3  // approve(address,uint256)
#define SELECTOR_MINT               0x40c10f19  // mint(address,uint256)
#define SELECTOR_BURN               0x9dc29fac  // burn(address,uint256)

// Stablecoin DEX Functions
#define SELECTOR_SWAP_EXACT_IN      0x8803dbee  // swapExactAmountIn(address,address,uint256,uint256)
#define SELECTOR_SWAP_EXACT_OUT     0xf3d6c97a  // swapExactAmountOut(address,address,uint256,uint256)
#define SELECTOR_PLACE_ORDER        0xa51c3db3  // place(address,int24,uint128,bool)
#define SELECTOR_PLACE_FLIP         0x7c025200  // placeFlip(address,int24,int24,uint128,bool)
#define SELECTOR_CANCEL_ORDER       0x40e58ee5  // cancel(uint256)
#define SELECTOR_WITHDRAW           0x2e1a7d4d  // withdraw(address,uint256)

// Fee Manager Functions
#define SELECTOR_SET_USER_TOKEN     0x3e45e350  // setUserToken(address)
#define SELECTOR_DISTRIBUTE_FEES    0x7f3c4e5a  // distributeFees(address,address)

// TIP-403 Registry Functions
#define SELECTOR_CREATE_WHITELIST   0x1234abcd  // createWhitelistPolicy(address[])
#define SELECTOR_CREATE_BLACKLIST   0x5678efab  // createBlacklistPolicy(address[])
#define SELECTOR_MODIFY_WHITELIST   0x9abcdef0  // modifyWhitelist(uint256,address,bool)
#define SELECTOR_MODIFY_BLACKLIST   0x1357ace0  // modifyBlacklist(uint256,address,bool)

// Selectors list using X-macro pattern
#define SELECTORS_LIST(X)                           \
    X(TIP20_TRANSFER, SELECTOR_TRANSFER)            \
    X(TIP20_TRANSFER_FROM, SELECTOR_TRANSFER_FROM)  \
    X(TIP20_TRANSFER_MEMO, SELECTOR_TRANSFER_MEMO)  \
    X(TIP20_APPROVE, SELECTOR_APPROVE)              \
    X(TIP20_MINT, SELECTOR_MINT)                    \
    X(TIP20_BURN, SELECTOR_BURN)                    \
    X(DEX_SWAP_EXACT_IN, SELECTOR_SWAP_EXACT_IN)    \
    X(DEX_SWAP_EXACT_OUT, SELECTOR_SWAP_EXACT_OUT)  \
    X(DEX_PLACE_ORDER, SELECTOR_PLACE_ORDER)        \
    X(DEX_CANCEL_ORDER, SELECTOR_CANCEL_ORDER)      \
    X(DEX_WITHDRAW, SELECTOR_WITHDRAW)              \
    X(FEE_SET_USER_TOKEN, SELECTOR_SET_USER_TOKEN)

// Xmacro helpers to define the enum and map
#define TO_ENUM(selector_name, selector_id)  selector_name,
#define TO_VALUE(selector_name, selector_id) selector_id,

typedef enum selector_e {
    SELECTORS_LIST(TO_ENUM) SELECTOR_COUNT,
} selector_t;

extern const uint32_t SELECTORS[SELECTOR_COUNT];

// Parameter parsing states
typedef enum {
    // TIP-20 transfer params
    PARAM_RECIPIENT = 0,
    PARAM_AMOUNT,
    PARAM_MEMO,
    PARAM_SPENDER,
    PARAM_FROM,
    
    // DEX swap params
    PARAM_TOKEN_IN,
    PARAM_TOKEN_OUT,
    PARAM_AMOUNT_IN,
    PARAM_AMOUNT_OUT,
    PARAM_MIN_AMOUNT,
    PARAM_MAX_AMOUNT,
    
    // DEX order params
    PARAM_TOKEN,
    PARAM_TICK,
    PARAM_FLIP_TICK,
    PARAM_ORDER_AMOUNT,
    PARAM_IS_BID,
    PARAM_ORDER_ID,
    
    // Fee manager params
    PARAM_FEE_TOKEN,
    PARAM_VALIDATOR,
    
    PARAM_UNEXPECTED,
} parameter_t;

// Plugin context - shared memory with Ethereum app (max 5 * 32 = 160 bytes)
typedef struct context_s {
    // Common fields for display
    uint8_t recipient[ADDRESS_LENGTH];
    uint8_t amount[INT256_LENGTH];
    uint8_t memo[32];
    bool has_memo;
    
    // Token info
    uint8_t token_address[ADDRESS_LENGTH];
    char token_symbol[MAX_TICKER_LEN];
    uint8_t token_decimals;
    bool token_found;
    
    // DEX specific
    uint8_t token_in[ADDRESS_LENGTH];
    uint8_t token_out[ADDRESS_LENGTH];
    uint8_t amount_in[INT256_LENGTH];
    uint8_t amount_out[INT256_LENGTH];
    int32_t tick;
    bool is_bid;
    
    // Parsing state
    parameter_t next_param;
    selector_t selectorIndex;
    uint16_t offset;
    bool go_to_offset;
} context_t;

// Ensure context fits in plugin memory
ASSERT_SIZEOF_PLUGIN_CONTEXT(context_t);

// Helper to check if address is a TIP-20 token (0x20c0... prefix)
static inline bool is_tip20_address(const uint8_t *address) {
    return address[0] == 0x20 && address[1] == 0xc0;
}

// Helper to format TIP-20 amounts (6 decimals)
#define TIP20_DECIMALS 6
