/*******************************************************************************
 *   Tempo Ledger Plugin
 *   (c) 2026 Tempo
 ********************************************************************************/

#include "plugin.h"

void handle_finalize(ethPluginFinalize_t *msg) {
    context_t *context = (context_t *) msg->pluginContext;

    msg->uiType = ETH_UI_TYPE_GENERIC;

    // Set number of screens based on the function
    switch (context->selectorIndex) {
        case TIP20_TRANSFER:
        case TIP20_MINT:
            msg->numScreens = 2;  // To, Amount
            break;
            
        case TIP20_TRANSFER_MEMO:
            msg->numScreens = 3;  // To, Amount, Memo
            break;
            
        case TIP20_TRANSFER_FROM:
        case TIP20_BURN:
            msg->numScreens = 2;  // To, Amount (from displayed implicitly)
            break;
            
        case TIP20_APPROVE:
            msg->numScreens = 2;  // Spender, Allowance
            break;
            
        case DEX_SWAP_EXACT_IN:
            msg->numScreens = 2;  // Sell, Min Receive
            break;
            
        case DEX_SWAP_EXACT_OUT:
            msg->numScreens = 2;  // Buy, Max Spend
            break;
            
        case DEX_PLACE_ORDER:
            msg->numScreens = 4;  // Order Type, Token, Price, Amount
            break;
            
        case DEX_CANCEL_ORDER:
            msg->numScreens = 1;  // Order ID
            break;
            
        case DEX_WITHDRAW:
            msg->numScreens = 2;  // Token, Amount
            break;
            
        case FEE_SET_USER_TOKEN:
            msg->numScreens = 1;  // Fee Token
            break;
            
        default:
            PRINTF("Selector index not supported for finalize: %d\n", context->selectorIndex);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            return;
    }

    // Request token information for TIP-20 token operations
    // The Ethereum app will provide token info if it knows about the token
    switch (context->selectorIndex) {
        case TIP20_TRANSFER:
        case TIP20_TRANSFER_MEMO:
        case TIP20_TRANSFER_FROM:
        case TIP20_APPROVE:
        case TIP20_MINT:
        case TIP20_BURN:
            // Token info will come from the contract address (msg->destAddress)
            msg->tokenLookup1 = msg->address;
            break;
            
        case DEX_SWAP_EXACT_IN:
        case DEX_SWAP_EXACT_OUT:
            // Look up both tokens involved in swap
            msg->tokenLookup1 = context->token_in;
            msg->tokenLookup2 = context->token_out;
            break;
            
        case DEX_PLACE_ORDER:
        case DEX_WITHDRAW:
            msg->tokenLookup1 = context->token_address;
            break;
            
        case FEE_SET_USER_TOKEN:
            msg->tokenLookup1 = context->token_address;
            break;
            
        default:
            break;
    }

    msg->result = ETH_PLUGIN_RESULT_OK;
}
