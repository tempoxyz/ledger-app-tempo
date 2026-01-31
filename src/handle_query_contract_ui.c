/*******************************************************************************
 *   Tempo Ledger Plugin
 *   (c) 2026 Tempo
 ********************************************************************************/

#include "plugin.h"

// Forward declaration
extern bool lookup_tip20_token(const uint8_t *address, char *symbol, uint8_t *decimals);

// Format a TIP-20 amount with 6 decimals
static bool format_tip20_amount(const uint8_t *amount, 
                                 size_t amount_len,
                                 const char *ticker,
                                 char *out,
                                 size_t out_len) {
    return amountToString(amount, amount_len, TIP20_DECIMALS, ticker, out, out_len);
}

// Format address with 0x prefix
static bool format_address(const uint8_t *address, char *out, size_t out_len) {
    if (out_len < 43) return false;
    out[0] = '0';
    out[1] = 'x';
    return getEthAddressStringFromBinary(address, out + 2, 0);
}

// Format memo as hex or ASCII if printable
static void format_memo(const uint8_t *memo, char *out, size_t out_len) {
    bool is_printable = true;
    size_t text_len = 0;
    
    // Check if memo is printable ASCII (null-terminated or full 32 bytes)
    for (int i = 0; i < 32 && memo[i] != 0; i++) {
        if (memo[i] < 32 || memo[i] > 126) {
            is_printable = false;
            break;
        }
        text_len++;
    }
    
    if (is_printable && text_len > 0 && text_len < out_len) {
        memcpy(out, memo, text_len);
        out[text_len] = '\0';
    } else {
        // Format as truncated hex: 0x1234...5678
        if (out_len >= 15) {
            snprintf(out, out_len, "0x%02x%02x...%02x%02x", 
                     memo[0], memo[1], memo[30], memo[31]);
        }
    }
}

// Format tick as price (PRICE_SCALE + tick) / PRICE_SCALE
static void format_tick(int32_t tick, char *out, size_t out_len) {
    // PRICE_SCALE = 100000, so price = (100000 + tick) / 100000
    int32_t price_scaled = 100000 + tick;
    int32_t integer_part = price_scaled / 100000;
    int32_t decimal_part = price_scaled % 100000;
    if (decimal_part < 0) decimal_part = -decimal_part;
    
    snprintf(out, out_len, "%d.%05d", integer_part, decimal_part);
}

// ============================================================================
// TIP-20 Transfer UI
// ============================================================================

static bool set_transfer_recipient_ui(ethQueryContractUI_t *msg, context_t *context) {
    strlcpy(msg->title, "To", msg->titleLength);
    return format_address(context->recipient, msg->msg, msg->msgLength);
}

static bool set_transfer_amount_ui(ethQueryContractUI_t *msg, context_t *context) {
    strlcpy(msg->title, "Amount", msg->titleLength);
    
    const char *ticker = context->token_found ? context->token_symbol : "TIP-20";
    return format_tip20_amount(context->amount, sizeof(context->amount), 
                                ticker, msg->msg, msg->msgLength);
}

static bool set_transfer_memo_ui(ethQueryContractUI_t *msg, context_t *context) {
    strlcpy(msg->title, "Memo", msg->titleLength);
    format_memo(context->memo, msg->msg, msg->msgLength);
    return true;
}

static void handle_transfer_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    
    switch (msg->screenIndex) {
        case 0:
            ret = set_transfer_recipient_ui(msg, context);
            break;
        case 1:
            ret = set_transfer_amount_ui(msg, context);
            break;
        default:
            PRINTF("Invalid screen index for transfer: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

static void handle_transfer_memo_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    
    switch (msg->screenIndex) {
        case 0:
            ret = set_transfer_recipient_ui(msg, context);
            break;
        case 1:
            ret = set_transfer_amount_ui(msg, context);
            break;
        case 2:
            ret = set_transfer_memo_ui(msg, context);
            break;
        default:
            PRINTF("Invalid screen index for transferMemo: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

// ============================================================================
// TIP-20 Approve UI
// ============================================================================

static void handle_approve_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    
    switch (msg->screenIndex) {
        case 0:
            strlcpy(msg->title, "Spender", msg->titleLength);
            ret = format_address(context->recipient, msg->msg, msg->msgLength);
            break;
        case 1:
            strlcpy(msg->title, "Allowance", msg->titleLength);
            ret = format_tip20_amount(context->amount, sizeof(context->amount),
                                       context->token_found ? context->token_symbol : "TIP-20",
                                       msg->msg, msg->msgLength);
            break;
        default:
            PRINTF("Invalid screen index for approve: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

// ============================================================================
// DEX Swap UI
// ============================================================================

static void handle_swap_exact_in_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    char token_symbol[MAX_TICKER_LEN];
    uint8_t decimals;
    
    switch (msg->screenIndex) {
        case 0:
            strlcpy(msg->title, "Sell", msg->titleLength);
            lookup_tip20_token(context->token_in, token_symbol, &decimals);
            ret = format_tip20_amount(context->amount_in, sizeof(context->amount_in),
                                       token_symbol, msg->msg, msg->msgLength);
            break;
        case 1:
            strlcpy(msg->title, "Min. Receive", msg->titleLength);
            lookup_tip20_token(context->token_out, token_symbol, &decimals);
            ret = format_tip20_amount(context->amount_out, sizeof(context->amount_out),
                                       token_symbol, msg->msg, msg->msgLength);
            break;
        default:
            PRINTF("Invalid screen index for swapExactIn: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

static void handle_swap_exact_out_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    char token_symbol[MAX_TICKER_LEN];
    uint8_t decimals;
    
    switch (msg->screenIndex) {
        case 0:
            strlcpy(msg->title, "Buy", msg->titleLength);
            lookup_tip20_token(context->token_out, token_symbol, &decimals);
            ret = format_tip20_amount(context->amount_out, sizeof(context->amount_out),
                                       token_symbol, msg->msg, msg->msgLength);
            break;
        case 1:
            strlcpy(msg->title, "Max. Spend", msg->titleLength);
            lookup_tip20_token(context->token_in, token_symbol, &decimals);
            ret = format_tip20_amount(context->amount_in, sizeof(context->amount_in),
                                       token_symbol, msg->msg, msg->msgLength);
            break;
        default:
            PRINTF("Invalid screen index for swapExactOut: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

// ============================================================================
// DEX Order UI
// ============================================================================

static void handle_place_order_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    char token_symbol[MAX_TICKER_LEN];
    uint8_t decimals;
    
    switch (msg->screenIndex) {
        case 0:
            strlcpy(msg->title, "Order Type", msg->titleLength);
            strlcpy(msg->msg, context->is_bid ? "BID (Buy)" : "ASK (Sell)", msg->msgLength);
            ret = true;
            break;
        case 1:
            strlcpy(msg->title, "Token", msg->titleLength);
            lookup_tip20_token(context->token_address, token_symbol, &decimals);
            strlcpy(msg->msg, token_symbol, msg->msgLength);
            ret = true;
            break;
        case 2:
            strlcpy(msg->title, "Price", msg->titleLength);
            format_tick(context->tick, msg->msg, msg->msgLength);
            ret = true;
            break;
        case 3:
            strlcpy(msg->title, "Amount", msg->titleLength);
            lookup_tip20_token(context->token_address, token_symbol, &decimals);
            ret = format_tip20_amount(context->amount, sizeof(context->amount),
                                       token_symbol, msg->msg, msg->msgLength);
            break;
        default:
            PRINTF("Invalid screen index for placeOrder: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

static void handle_cancel_order_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    
    switch (msg->screenIndex) {
        case 0:
            strlcpy(msg->title, "Order ID", msg->titleLength);
            // Format order ID as decimal
            ret = amountToString(context->amount, sizeof(context->amount), 
                                 0, "", msg->msg, msg->msgLength);
            break;
        default:
            PRINTF("Invalid screen index for cancelOrder: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

static void handle_withdraw_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    char token_symbol[MAX_TICKER_LEN];
    uint8_t decimals;
    
    switch (msg->screenIndex) {
        case 0:
            strlcpy(msg->title, "Token", msg->titleLength);
            lookup_tip20_token(context->token_address, token_symbol, &decimals);
            strlcpy(msg->msg, token_symbol, msg->msgLength);
            ret = true;
            break;
        case 1:
            strlcpy(msg->title, "Amount", msg->titleLength);
            lookup_tip20_token(context->token_address, token_symbol, &decimals);
            ret = format_tip20_amount(context->amount, sizeof(context->amount),
                                       token_symbol, msg->msg, msg->msgLength);
            break;
        default:
            PRINTF("Invalid screen index for withdraw: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

// ============================================================================
// Fee Manager UI
// ============================================================================

static void handle_set_user_token_ui(ethQueryContractUI_t *msg, context_t *context) {
    bool ret = false;
    char token_symbol[MAX_TICKER_LEN];
    uint8_t decimals;
    
    switch (msg->screenIndex) {
        case 0:
            strlcpy(msg->title, "Fee Token", msg->titleLength);
            if (lookup_tip20_token(context->token_address, token_symbol, &decimals)) {
                strlcpy(msg->msg, token_symbol, msg->msgLength);
            } else {
                ret = format_address(context->token_address, msg->msg, msg->msgLength);
                break;
            }
            ret = true;
            break;
        default:
            PRINTF("Invalid screen index for setUserToken: %d\n", msg->screenIndex);
            break;
    }
    
    msg->result = ret ? ETH_PLUGIN_RESULT_OK : ETH_PLUGIN_RESULT_ERROR;
}

// ============================================================================
// Main UI Handler
// ============================================================================

void handle_query_contract_ui(ethQueryContractUI_t *msg) {
    context_t *context = (context_t *) msg->pluginContext;

    memset(msg->title, 0, msg->titleLength);
    memset(msg->msg, 0, msg->msgLength);

    switch (context->selectorIndex) {
        case TIP20_TRANSFER:
        case TIP20_MINT:
            handle_transfer_ui(msg, context);
            break;
        case TIP20_TRANSFER_MEMO:
            handle_transfer_memo_ui(msg, context);
            break;
        case TIP20_TRANSFER_FROM:
        case TIP20_BURN:
            handle_transfer_ui(msg, context);  // Same display
            break;
        case TIP20_APPROVE:
            handle_approve_ui(msg, context);
            break;
        case DEX_SWAP_EXACT_IN:
            handle_swap_exact_in_ui(msg, context);
            break;
        case DEX_SWAP_EXACT_OUT:
            handle_swap_exact_out_ui(msg, context);
            break;
        case DEX_PLACE_ORDER:
            handle_place_order_ui(msg, context);
            break;
        case DEX_CANCEL_ORDER:
            handle_cancel_order_ui(msg, context);
            break;
        case DEX_WITHDRAW:
            handle_withdraw_ui(msg, context);
            break;
        case FEE_SET_USER_TOKEN:
            handle_set_user_token_ui(msg, context);
            break;
        default:
            PRINTF("Selector index not supported for UI: %d\n", context->selectorIndex);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            break;
    }
}
