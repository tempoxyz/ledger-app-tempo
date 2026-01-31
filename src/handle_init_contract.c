/*******************************************************************************
 *   Tempo Ledger Plugin
 *   (c) 2026 Tempo
 ********************************************************************************/

#include "plugin_utils.h"
#include "plugin.h"

void handle_init_contract(ethPluginInitContract_t *msg) {
    if (msg->interfaceVersion != ETH_PLUGIN_INTERFACE_VERSION_LATEST) {
        msg->result = ETH_PLUGIN_RESULT_UNAVAILABLE;
        return;
    }

    if (msg->pluginContextLength < sizeof(context_t)) {
        PRINTF("Plugin parameters structure is bigger than allowed size\n");
        msg->result = ETH_PLUGIN_RESULT_ERROR;
        return;
    }

    context_t *context = (context_t *) msg->pluginContext;
    memset(context, 0, sizeof(*context));

    size_t index;
    if (!find_selector(U4BE(msg->selector, 0), SELECTORS, SELECTOR_COUNT, &index)) {
        PRINTF("Error: selector not found!\n");
        msg->result = ETH_PLUGIN_RESULT_UNAVAILABLE;
        return;
    }
    
    context->selectorIndex = index;
    if ((size_t) context->selectorIndex != index) {
        PRINTF("Error: overflow detected on selector index!\n");
        msg->result = ETH_PLUGIN_RESULT_ERROR;
        return;
    }

    // Set initial parsing state based on function
    switch (context->selectorIndex) {
        // TIP-20 transfer(address to, uint256 amount)
        case TIP20_TRANSFER:
            context->next_param = PARAM_RECIPIENT;
            break;
            
        // TIP-20 transferWithMemo(address to, uint256 amount, bytes32 memo)
        case TIP20_TRANSFER_MEMO:
            context->next_param = PARAM_RECIPIENT;
            break;
            
        // TIP-20 transferFrom(address from, address to, uint256 amount)
        case TIP20_TRANSFER_FROM:
            context->next_param = PARAM_FROM;
            break;
            
        // TIP-20 approve(address spender, uint256 amount)
        case TIP20_APPROVE:
            context->next_param = PARAM_SPENDER;
            break;
            
        // TIP-20 mint(address to, uint256 amount)
        case TIP20_MINT:
            context->next_param = PARAM_RECIPIENT;
            break;
            
        // TIP-20 burn(address from, uint256 amount)
        case TIP20_BURN:
            context->next_param = PARAM_FROM;
            break;
            
        // DEX swapExactAmountIn(address tokenIn, address tokenOut, uint256 amountIn, uint256 minOut)
        case DEX_SWAP_EXACT_IN:
            context->next_param = PARAM_TOKEN_IN;
            break;
            
        // DEX swapExactAmountOut(address tokenIn, address tokenOut, uint256 amountOut, uint256 maxIn)
        case DEX_SWAP_EXACT_OUT:
            context->next_param = PARAM_TOKEN_IN;
            break;
            
        // DEX place(address token, int24 tick, uint128 amount, bool isBid)
        case DEX_PLACE_ORDER:
            context->next_param = PARAM_TOKEN;
            break;
            
        // DEX cancel(uint256 orderId)
        case DEX_CANCEL_ORDER:
            context->next_param = PARAM_ORDER_ID;
            break;
            
        // DEX withdraw(address token, uint256 amount)
        case DEX_WITHDRAW:
            context->next_param = PARAM_TOKEN;
            break;
            
        // Fee Manager setUserToken(address token)
        case FEE_SET_USER_TOKEN:
            context->next_param = PARAM_FEE_TOKEN;
            break;

        default:
            PRINTF("Missing selectorIndex: %d\n", context->selectorIndex);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            return;
    }

    msg->result = ETH_PLUGIN_RESULT_OK;
}
