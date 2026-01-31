/*******************************************************************************
 *   Tempo Ledger Plugin
 *   (c) 2026 Tempo
 ********************************************************************************/

#include "plugin.h"

// Handle TIP-20 transfer(address to, uint256 amount)
static void handle_transfer(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_RECIPIENT:
            copy_address(context->recipient, msg->parameter, sizeof(context->recipient));
            context->next_param = PARAM_AMOUNT;
            break;
        case PARAM_AMOUNT:
            copy_parameter(context->amount, msg->parameter, sizeof(context->amount));
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in transfer: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle TIP-20 transferWithMemo(address to, uint256 amount, bytes32 memo)
static void handle_transfer_memo(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_RECIPIENT:
            copy_address(context->recipient, msg->parameter, sizeof(context->recipient));
            context->next_param = PARAM_AMOUNT;
            break;
        case PARAM_AMOUNT:
            copy_parameter(context->amount, msg->parameter, sizeof(context->amount));
            context->next_param = PARAM_MEMO;
            break;
        case PARAM_MEMO:
            memcpy(context->memo, msg->parameter, sizeof(context->memo));
            context->has_memo = true;
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in transferWithMemo: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle TIP-20 transferFrom(address from, address to, uint256 amount)
static void handle_transfer_from(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_FROM:
            // We store 'from' in token_address temporarily
            copy_address(context->token_address, msg->parameter, sizeof(context->token_address));
            context->next_param = PARAM_RECIPIENT;
            break;
        case PARAM_RECIPIENT:
            copy_address(context->recipient, msg->parameter, sizeof(context->recipient));
            context->next_param = PARAM_AMOUNT;
            break;
        case PARAM_AMOUNT:
            copy_parameter(context->amount, msg->parameter, sizeof(context->amount));
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in transferFrom: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle TIP-20 approve(address spender, uint256 amount)
static void handle_approve(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_SPENDER:
            copy_address(context->recipient, msg->parameter, sizeof(context->recipient));
            context->next_param = PARAM_AMOUNT;
            break;
        case PARAM_AMOUNT:
            copy_parameter(context->amount, msg->parameter, sizeof(context->amount));
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in approve: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle DEX swapExactAmountIn(address tokenIn, address tokenOut, uint256 amountIn, uint256 minOut)
static void handle_swap_exact_in(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_TOKEN_IN:
            copy_address(context->token_in, msg->parameter, sizeof(context->token_in));
            context->next_param = PARAM_TOKEN_OUT;
            break;
        case PARAM_TOKEN_OUT:
            copy_address(context->token_out, msg->parameter, sizeof(context->token_out));
            context->next_param = PARAM_AMOUNT_IN;
            break;
        case PARAM_AMOUNT_IN:
            copy_parameter(context->amount_in, msg->parameter, sizeof(context->amount_in));
            context->next_param = PARAM_MIN_AMOUNT;
            break;
        case PARAM_MIN_AMOUNT:
            copy_parameter(context->amount_out, msg->parameter, sizeof(context->amount_out));
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in swapExactIn: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle DEX swapExactAmountOut(address tokenIn, address tokenOut, uint256 amountOut, uint256 maxIn)
static void handle_swap_exact_out(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_TOKEN_IN:
            copy_address(context->token_in, msg->parameter, sizeof(context->token_in));
            context->next_param = PARAM_TOKEN_OUT;
            break;
        case PARAM_TOKEN_OUT:
            copy_address(context->token_out, msg->parameter, sizeof(context->token_out));
            context->next_param = PARAM_AMOUNT_OUT;
            break;
        case PARAM_AMOUNT_OUT:
            copy_parameter(context->amount_out, msg->parameter, sizeof(context->amount_out));
            context->next_param = PARAM_MAX_AMOUNT;
            break;
        case PARAM_MAX_AMOUNT:
            copy_parameter(context->amount_in, msg->parameter, sizeof(context->amount_in));
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in swapExactOut: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle DEX place(address token, int24 tick, uint128 amount, bool isBid)
static void handle_place_order(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_TOKEN:
            copy_address(context->token_address, msg->parameter, sizeof(context->token_address));
            context->next_param = PARAM_TICK;
            break;
        case PARAM_TICK:
            // int24 is right-aligned in 32 bytes, read as int32 and mask
            context->tick = (int32_t) U4BE(msg->parameter, PARAMETER_LENGTH - 4);
            // Sign extend from 24-bit
            if (context->tick & 0x800000) {
                context->tick |= 0xFF000000;
            }
            context->next_param = PARAM_ORDER_AMOUNT;
            break;
        case PARAM_ORDER_AMOUNT:
            copy_parameter(context->amount, msg->parameter, sizeof(context->amount));
            context->next_param = PARAM_IS_BID;
            break;
        case PARAM_IS_BID:
            context->is_bid = (msg->parameter[PARAMETER_LENGTH - 1] != 0);
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in placeOrder: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle DEX cancel(uint256 orderId)
static void handle_cancel_order(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_ORDER_ID:
            copy_parameter(context->amount, msg->parameter, sizeof(context->amount));
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in cancelOrder: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle DEX withdraw(address token, uint256 amount)
static void handle_withdraw(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_TOKEN:
            copy_address(context->token_address, msg->parameter, sizeof(context->token_address));
            context->next_param = PARAM_AMOUNT;
            break;
        case PARAM_AMOUNT:
            copy_parameter(context->amount, msg->parameter, sizeof(context->amount));
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in withdraw: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

// Handle Fee Manager setUserToken(address token)
static void handle_set_user_token(ethPluginProvideParameter_t *msg, context_t *context) {
    switch (context->next_param) {
        case PARAM_FEE_TOKEN:
            copy_address(context->token_address, msg->parameter, sizeof(context->token_address));
            context->next_param = PARAM_UNEXPECTED;
            break;
        default:
            PRINTF("Unexpected param in setUserToken: %d\n", context->next_param);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}

void handle_provide_parameter(ethPluginProvideParameter_t *msg) {
    context_t *context = (context_t *) msg->pluginContext;
    
    PRINTF("plugin provide parameter: offset %d\nBytes: %.*H\n",
           msg->parameterOffset,
           PARAMETER_LENGTH,
           msg->parameter);

    msg->result = ETH_PLUGIN_RESULT_OK;

    switch (context->selectorIndex) {
        case TIP20_TRANSFER:
            handle_transfer(msg, context);
            break;
        case TIP20_TRANSFER_MEMO:
            handle_transfer_memo(msg, context);
            break;
        case TIP20_TRANSFER_FROM:
            handle_transfer_from(msg, context);
            break;
        case TIP20_APPROVE:
            handle_approve(msg, context);
            break;
        case TIP20_MINT:
            handle_transfer(msg, context);  // Same params as transfer
            break;
        case TIP20_BURN:
            handle_transfer_from(msg, context);  // burn(from, amount)
            break;
        case DEX_SWAP_EXACT_IN:
            handle_swap_exact_in(msg, context);
            break;
        case DEX_SWAP_EXACT_OUT:
            handle_swap_exact_out(msg, context);
            break;
        case DEX_PLACE_ORDER:
            handle_place_order(msg, context);
            break;
        case DEX_CANCEL_ORDER:
            handle_cancel_order(msg, context);
            break;
        case DEX_WITHDRAW:
            handle_withdraw(msg, context);
            break;
        case FEE_SET_USER_TOKEN:
            handle_set_user_token(msg, context);
            break;
        default:
            PRINTF("Selector Index not supported: %d\n", context->selectorIndex);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}
