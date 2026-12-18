#define DUCKDB_EXTENSION_MAIN

#include "veerswap_address_extension.hpp"
#include "duckdb.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/function/scalar_function.hpp"
#include <duckdb/parser/parsed_data/create_scalar_function_info.hpp>

#include <algorithm>
#include <cctype>
#include <regex>
#include <string>

namespace duckdb {

static std::string ToLowerTrim(const std::string &input) {
	size_t start = 0;
	while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
		start++;
	}
	size_t end = input.size();
	while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
		end--;
	}
	std::string out = input.substr(start, end - start);
	std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
	return out;
}

static std::string TrimStr(const std::string &input) {
	size_t start = 0;
	while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
		start++;
	}
	size_t end = input.size();
	while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
		end--;
	}
	return input.substr(start, end - start);
}

static bool IsValidCryptoAddress(const std::string &network_raw, const std::string &addr_raw) {
	const std::string net = ToLowerTrim(network_raw);
	const std::string addr = TrimStr(addr_raw);
	if (net.empty() || addr.empty()) {
		return false;
	}
	if (net == "eth" || net == "ethereum" || net == "bsc" || net == "polygon" || net == "arb" || net == "arbitrum" ||
	    net == "base" || net == "op" || net == "optimism" || net == "avax" || net == "evm") {
		static const std::regex re("^0x[0-9a-fA-F]{40}$");
		return std::regex_match(addr, re);
	}
	if (net == "btc" || net == "bitcoin") {
		static const std::regex re("^(bc1|[13])[a-zA-HJ-NP-Z0-9]{25,62}$");
		return std::regex_match(addr, re);
	}
	if (net == "ltc" || net == "litecoin") {
		static const std::regex re("^(ltc1|[LM3])[a-zA-HJ-NP-Z0-9]{25,62}$");
		return std::regex_match(addr, re);
	}
	if (net == "bch" || net == "bitcoincash") {
		static const std::regex re("^((bitcoincash:)?[qp][a-z0-9]{41}|[13][a-zA-HJ-NP-Z0-9]{25,34})$");
		return std::regex_match(addr, re);
	}
	if (net == "dash") {
		static const std::regex re("^[X7][1-9A-HJ-NP-Za-km-z]{33}$");
		return std::regex_match(addr, re);
	}
	if (net == "sol" || net == "solana") {
		static const std::regex re("^[1-9A-HJ-NP-Za-km-z]{32,44}$");
		return std::regex_match(addr, re);
	}
	if (net == "trx" || net == "tron") {
		static const std::regex re("^T[1-9A-HJ-NP-Za-km-z]{33}$");
		return std::regex_match(addr, re);
	}
	if (net == "xrp" || net == "ripple") {
		static const std::regex re("^r[1-9A-HJ-NP-Za-km-z]{24,34}$");
		return std::regex_match(addr, re);
	}
	if (net == "xlm" || net == "stellar") {
		static const std::regex re("^G[A-Z2-7]{55}$");
		return std::regex_match(addr, re);
	}
	if (net == "ton") {
		static const std::regex re("^(EQ|UQ)[A-Za-z0-9_-]{46}$");
		return std::regex_match(addr, re);
	}
	return false;
}

static bool IsMemoRequired(const std::string &network_raw) {
	const std::string net = ToLowerTrim(network_raw);
	return net == "xrp" || net == "ripple" || net == "xlm" || net == "stellar" || net == "ton" || net == "eos" ||
	       net == "atom" || net == "cosmos" || net == "hbar";
}

inline void CryptoAddressValidFun(DataChunk &args, ExpressionState &state, Vector &result) {
	auto &net_vec = args.data[0];
	auto &addr_vec = args.data[1];
	BinaryExecutor::Execute<string_t, string_t, bool>(
	    net_vec, addr_vec, result, args.size(),
	    [&](string_t net, string_t addr) { return IsValidCryptoAddress(net.GetString(), addr.GetString()); });
}

inline void CryptoMemoRequiredFun(DataChunk &args, ExpressionState &state, Vector &result) {
	auto &net_vec = args.data[0];
	UnaryExecutor::Execute<string_t, bool>(net_vec, result, args.size(),
	                                       [&](string_t net) { return IsMemoRequired(net.GetString()); });
}

static void LoadInternal(ExtensionLoader &loader) {
	auto valid_fn = ScalarFunction("crypto_address_valid", {LogicalType::VARCHAR, LogicalType::VARCHAR},
	                               LogicalType::BOOLEAN, CryptoAddressValidFun);
	loader.RegisterFunction(valid_fn);

	auto memo_fn = ScalarFunction("crypto_memo_required", {LogicalType::VARCHAR}, LogicalType::BOOLEAN,
	                              CryptoMemoRequiredFun);
	loader.RegisterFunction(memo_fn);
}

void VeerswapAddressExtension::Load(ExtensionLoader &loader) {
	LoadInternal(loader);
}

std::string VeerswapAddressExtension::Name() {
	return "veerswap_address";
}

std::string VeerswapAddressExtension::Version() const {
#ifdef EXT_VERSION_VEERSWAP_ADDRESS
	return EXT_VERSION_VEERSWAP_ADDRESS;
#else
	return "";
#endif
}

} // namespace duckdb

extern "C" {

DUCKDB_CPP_EXTENSION_ENTRY(veerswap_address, loader) {
	duckdb::LoadInternal(loader);
}
}
