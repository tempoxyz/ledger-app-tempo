# Tempo Ledger Plugin - Technical Specification

## About

This plugin provides **clear signing** for Tempo blockchain transactions on Ledger hardware wallets. It enables users to see human-readable transaction details on their Ledger device before signing.

Tempo is a payments-focused EVM blockchain with:
- **TIP-20 tokens**: Enshrined token standard (6 decimals, precompile-based)
- **Stablecoin DEX**: Enshrined orderbook exchange
- **USD gas payments**: Gas paid in stablecoins, not volatile tokens

## Networks

| Network | Chain ID | Smart Contracts |
|---------|----------|-----------------|
| Tempo Mainnet | 98985 | TIP-20, Stablecoin DEX, Fee Manager |

## System Contract Addresses

| Contract | Address |
|----------|---------|
| TIP-20 Factory | `0x20fc000000000000000000000000000000000000` |
| pathUSD | `0x20c0000000000000000000000000000000000000` |
| TIP-20 Tokens | `0x20c0000000000000000000000000000000{id}` |
| TIP-403 Registry | `0x403c000000000000000000000000000000000000` |
| Fee Manager | `0xfeec000000000000000000000000000000000000` |
| Stablecoin DEX | `0xdec0000000000000000000000000000000000000` |

## Supported Functions

### TIP-20 Token Operations

| Function | Selector | Displayed Parameters |
|----------|----------|---------------------|
| `transfer(address,uint256)` | `0xa9059cbb` | To, Amount |
| `transferWithMemo(address,uint256,bytes32)` | `0x12514bba` | To, Amount, Memo |
| `transferFrom(address,address,uint256)` | `0x23b872dd` | To, Amount |
| `approve(address,uint256)` | `0x095ea7b3` | Spender, Allowance |
| `mint(address,uint256)` | `0x40c10f19` | To, Amount |
| `burn(address,uint256)` | `0x9dc29fac` | From, Amount |

### Stablecoin DEX Operations

| Function | Selector | Displayed Parameters |
|----------|----------|---------------------|
| `swapExactAmountIn(address,address,uint256,uint256)` | `0x8803dbee` | Sell, Min. Receive |
| `swapExactAmountOut(address,address,uint256,uint256)` | `0xf3d6c97a` | Buy, Max. Spend |
| `place(address,int24,uint128,bool)` | `0xa51c3db3` | Order Type, Token, Price, Amount |
| `cancel(uint256)` | `0x40e58ee5` | Order ID |
| `withdraw(address,uint256)` | `0x2e1a7d4d` | Token, Amount |

### Fee Manager Operations

| Function | Selector | Displayed Parameters |
|----------|----------|---------------------|
| `setUserToken(address)` | `0x3e45e350` | Fee Token |

## Display Format

### Amounts
- TIP-20 amounts are displayed with 6 decimal places
- Known tokens (pathUSD) show their symbol
- Unknown TIP-20 tokens show "TIP-20"

### Addresses
- All addresses are displayed with `0x` prefix
- Full 40-character hex representation

### Memos
- Printable ASCII memos are shown as text
- Binary memos are shown as truncated hex: `0xABCD...WXYZ`

### Prices (DEX)
- Ticks are converted to human-readable prices
- Format: `1.00100` (for +10 bps from par)

## Build Instructions

```bash
# Clone with submodules
git clone --recursive https://github.com/tempoxyz/ledger-app-tempo

# Build for Nano X
make BOLOS_SDK=$NANOX_SDK

# Run tests
cd tests && pytest
```

## Security Considerations

1. **Clear Signing**: All transaction parameters are displayed on device
2. **No Blind Signing**: Users always see what they're signing
3. **Token Verification**: Known tokens display verified symbols
4. **Memo Display**: Payment memos are shown for verification
