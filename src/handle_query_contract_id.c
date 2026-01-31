/*******************************************************************************
 *   Tempo Ledger Plugin
 *   (c) 2026 Tempo
 ********************************************************************************/

#include "plugin.h"

void handle_query_contract_id(ethQueryContractID_t *msg) {
    const context_t *context = (const context_t *) msg->pluginContext;

    // Set the plugin name (shown at top of screen)
    strlcpy(msg->name, "Tempo", msg->nameLength);

    // Set the action name based on the function being called
    switch (context->selectorIndex) {
        case TIP20_TRANSFER:
            strlcpy(msg->version, "Transfer", msg->versionLength);
            break;
            
        case TIP20_TRANSFER_MEMO:
            strlcpy(msg->version, "Transfer w/ Memo", msg->versionLength);
            break;
            
        case TIP20_TRANSFER_FROM:
            strlcpy(msg->version, "Transfer From", msg->versionLength);
            break;
            
        case TIP20_APPROVE:
            strlcpy(msg->version, "Approve", msg->versionLength);
            break;
            
        case TIP20_MINT:
            strlcpy(msg->version, "Mint", msg->versionLength);
            break;
            
        case TIP20_BURN:
            strlcpy(msg->version, "Burn", msg->versionLength);
            break;
            
        case DEX_SWAP_EXACT_IN:
            strlcpy(msg->version, "Swap (Exact In)", msg->versionLength);
            break;
            
        case DEX_SWAP_EXACT_OUT:
            strlcpy(msg->version, "Swap (Exact Out)", msg->versionLength);
            break;
            
        case DEX_PLACE_ORDER:
            strlcpy(msg->version, "Place Order", msg->versionLength);
            break;
            
        case DEX_CANCEL_ORDER:
            strlcpy(msg->version, "Cancel Order", msg->versionLength);
            break;
            
        case DEX_WITHDRAW:
            strlcpy(msg->version, "Withdraw", msg->versionLength);
            break;
            
        case FEE_SET_USER_TOKEN:
            strlcpy(msg->version, "Set Fee Token", msg->versionLength);
            break;
            
        default:
            PRINTF("Selector index not supported for contract ID: %d\n", context->selectorIndex);
            msg->result = ETH_PLUGIN_RESULT_ERROR;
            return;
    }

    msg->result = ETH_PLUGIN_RESULT_OK;
}
