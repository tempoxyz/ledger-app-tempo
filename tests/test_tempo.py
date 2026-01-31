"""
Tempo Ledger Plugin Tests

Tests for TIP-20 transfers, DEX operations, and fee management on Tempo.
"""

import pytest
from web3 import Web3
from eth_typing import ChainId

# Tempo chain ID
TEMPO_CHAIN_ID = 98985

# Tempo system contracts
PATHUSD_ADDRESS = "0x20c0000000000000000000000000000000000000"
STABLECOIN_DEX_ADDRESS = "0xdec0000000000000000000000000000000000000"
FEE_MANAGER_ADDRESS = "0xfeec000000000000000000000000000000000000"

# Function selectors
SELECTOR_TRANSFER = bytes.fromhex("a9059cbb")
SELECTOR_TRANSFER_MEMO = bytes.fromhex("12514bba")
SELECTOR_APPROVE = bytes.fromhex("095ea7b3")
SELECTOR_SWAP_EXACT_IN = bytes.fromhex("8803dbee")
SELECTOR_PLACE_ORDER = bytes.fromhex("a51c3db3")
SELECTOR_SET_USER_TOKEN = bytes.fromhex("3e45e350")


def build_transfer_data(recipient: str, amount: int) -> bytes:
    """Build TIP-20 transfer calldata."""
    recipient_padded = bytes.fromhex(recipient[2:]).rjust(32, b'\x00')
    amount_padded = amount.to_bytes(32, 'big')
    return SELECTOR_TRANSFER + recipient_padded + amount_padded


def build_transfer_memo_data(recipient: str, amount: int, memo: bytes) -> bytes:
    """Build TIP-20 transferWithMemo calldata."""
    recipient_padded = bytes.fromhex(recipient[2:]).rjust(32, b'\x00')
    amount_padded = amount.to_bytes(32, 'big')
    memo_padded = memo.ljust(32, b'\x00')
    return SELECTOR_TRANSFER_MEMO + recipient_padded + amount_padded + memo_padded


def build_approve_data(spender: str, amount: int) -> bytes:
    """Build TIP-20 approve calldata."""
    spender_padded = bytes.fromhex(spender[2:]).rjust(32, b'\x00')
    amount_padded = amount.to_bytes(32, 'big')
    return SELECTOR_APPROVE + spender_padded + amount_padded


def build_swap_exact_in_data(token_in: str, token_out: str, amount_in: int, min_out: int) -> bytes:
    """Build DEX swapExactAmountIn calldata."""
    token_in_padded = bytes.fromhex(token_in[2:]).rjust(32, b'\x00')
    token_out_padded = bytes.fromhex(token_out[2:]).rjust(32, b'\x00')
    amount_in_padded = amount_in.to_bytes(32, 'big')
    min_out_padded = min_out.to_bytes(32, 'big')
    return SELECTOR_SWAP_EXACT_IN + token_in_padded + token_out_padded + amount_in_padded + min_out_padded


def build_set_user_token_data(token: str) -> bytes:
    """Build Fee Manager setUserToken calldata."""
    token_padded = bytes.fromhex(token[2:]).rjust(32, b'\x00')
    return SELECTOR_SET_USER_TOKEN + token_padded


class TestTIP20Transfer:
    """Test TIP-20 token transfer operations."""

    def test_transfer_calldata(self):
        """Verify transfer calldata encoding."""
        recipient = "0x1234567890123456789012345678901234567890"
        amount = 1000000  # 1 pathUSD (6 decimals)
        
        data = build_transfer_data(recipient, amount)
        
        assert data[:4] == SELECTOR_TRANSFER
        assert len(data) == 4 + 32 + 32  # selector + recipient + amount

    def test_transfer_memo_calldata(self):
        """Verify transferWithMemo calldata encoding."""
        recipient = "0x1234567890123456789012345678901234567890"
        amount = 5000000  # 5 pathUSD
        memo = b"Payment for invoice #123"
        
        data = build_transfer_memo_data(recipient, amount, memo)
        
        assert data[:4] == SELECTOR_TRANSFER_MEMO
        assert len(data) == 4 + 32 + 32 + 32  # selector + recipient + amount + memo


class TestTIP20Approve:
    """Test TIP-20 approve operations."""

    def test_approve_calldata(self):
        """Verify approve calldata encoding."""
        spender = STABLECOIN_DEX_ADDRESS
        amount = 2**256 - 1  # Max approval
        
        data = build_approve_data(spender, amount)
        
        assert data[:4] == SELECTOR_APPROVE
        assert len(data) == 4 + 32 + 32


class TestDEXSwap:
    """Test Stablecoin DEX swap operations."""

    def test_swap_exact_in_calldata(self):
        """Verify swapExactAmountIn calldata encoding."""
        token_in = PATHUSD_ADDRESS
        token_out = "0x20c0000000000000000000000000000000000001"  # Another TIP-20
        amount_in = 100000000  # 100 pathUSD
        min_out = 99500000    # 99.5 (0.5% slippage)
        
        data = build_swap_exact_in_data(token_in, token_out, amount_in, min_out)
        
        assert data[:4] == SELECTOR_SWAP_EXACT_IN
        assert len(data) == 4 + 32 + 32 + 32 + 32


class TestFeeManager:
    """Test Fee Manager operations."""

    def test_set_user_token_calldata(self):
        """Verify setUserToken calldata encoding."""
        fee_token = PATHUSD_ADDRESS
        
        data = build_set_user_token_data(fee_token)
        
        assert data[:4] == SELECTOR_SET_USER_TOKEN
        assert len(data) == 4 + 32


# Integration tests (require Speculos emulator)
# These would be run with pytest and the Ragger framework

@pytest.mark.skip(reason="Requires Speculos emulator")
class TestPluginIntegration:
    """Integration tests with Ledger Speculos emulator."""
    
    def test_tip20_transfer_display(self, backend):
        """Test that TIP-20 transfer shows correct screens."""
        # This would use the Ragger framework to:
        # 1. Send a TIP-20 transfer transaction
        # 2. Verify the screens show:
        #    - "Tempo" / "Transfer"
        #    - "To" / recipient address
        #    - "Amount" / formatted amount
        pass

    def test_tip20_transfer_memo_display(self, backend):
        """Test that transferWithMemo shows memo screen."""
        pass

    def test_dex_swap_display(self, backend):
        """Test that DEX swap shows correct screens."""
        pass

    def test_place_order_display(self, backend):
        """Test that place order shows all required info."""
        pass
