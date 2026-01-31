/*******************************************************************************
 *   Tempo Ledger Plugin
 *   (c) 2026 Tempo
 ********************************************************************************/

#include "plugin.h"

void handle_provide_token(ethPluginProvideInfo_t *msg) {
    context_t *context = (context_t *) msg->pluginContext;

    // Handle first token lookup
    if (msg->item1) {
        // Token info provided by Ethereum app
        strlcpy(context->token_symbol, (char *) msg->item1->token.ticker, MAX_TICKER_LEN);
        context->token_decimals = msg->item1->token.decimals;
        context->token_found = true;
        
        PRINTF("Token found: %s (decimals: %d)\n", 
               context->token_symbol, context->token_decimals);
    } else {
        // No token info from Ethereum app, try our built-in lookup
        extern bool lookup_tip20_token(const uint8_t *address, char *symbol, uint8_t *decimals);
        
        // Determine which address to look up based on selector
        const uint8_t *lookup_addr = NULL;
        
        switch (context->selectorIndex) {
            case TIP20_TRANSFER:
            case TIP20_TRANSFER_MEMO:
            case TIP20_TRANSFER_FROM:
            case TIP20_APPROVE:
            case TIP20_MINT:
            case TIP20_BURN:
                // For TIP-20 operations, the token is the contract being called
                // This comes from the destination address of the transaction
                lookup_addr = context->token_address;
                break;
                
            case DEX_SWAP_EXACT_IN:
            case DEX_SWAP_EXACT_OUT:
                lookup_addr = context->token_in;
                break;
                
            case DEX_PLACE_ORDER:
            case DEX_WITHDRAW:
            case FEE_SET_USER_TOKEN:
                lookup_addr = context->token_address;
                break;
                
            default:
                break;
        }
        
        if (lookup_addr != NULL) {
            context->token_found = lookup_tip20_token(lookup_addr, 
                                                       context->token_symbol,
                                                       &context->token_decimals);
        }
        
        if (!context->token_found) {
            // Default to TIP-20 generic
            strlcpy(context->token_symbol, "TIP-20", MAX_TICKER_LEN);
            context->token_decimals = TIP20_DECIMALS;
        }
    }

    // Handle second token lookup (for swaps)
    if (msg->item2) {
        // For swaps, item2 contains the output token
        // We could store this in additional context fields if needed
        PRINTF("Second token found: %s\n", msg->item2->token.ticker);
    }

    msg->result = ETH_PLUGIN_RESULT_OK;
}
