# duckdb-crypto-address

A dependency-free C++ DuckDB extension for validating multi-chain cryptocurrency wallet addresses and checking memo/destination-tag requirements directly in SQL.

## Functions

- `crypto_address_valid(network, address) -> BOOLEAN`
- `crypto_memo_required(network) -> BOOLEAN`

## Example

```sql
SELECT crypto_address_valid('eth', '0xd8dA6BF26964aF9D7eEd9e03E53415D37aA96045');
SELECT crypto_memo_required('xrp');
```

## Reference

See the [VeerSwap Wrong-Network & Memo Guide](https://veerswap.com/guides/wrong-network).

## License

MIT
