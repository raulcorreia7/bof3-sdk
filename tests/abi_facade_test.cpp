#include "sdk/abi.hpp"

#include <cassert>
#include <cstdint>
#include <cstdio>

namespace
{
int g_reports = 0;
abi_status_t g_status = ABI_STATUS_OK;

void record_diagnostic(void*, const abi_diagnostic_record_t* record)
{
    g_reports++;
    g_status = record->status;
}
} // namespace

int main()
{
    constexpr std::uint32_t version = ABI_MAKE_VERSION(1, 2, 3);
    const auto header = sdk::header_for<abi_diagnostic_record_t>(version);
    assert(header.abi_version == version);
    assert(header.struct_size == sizeof(abi_diagnostic_record_t));
    assert(sdk::header_compatible(header, ABI_MAKE_VERSION(1, 0, 0), sizeof(abi_header_t)));
    assert(!sdk::header_compatible(header, ABI_MAKE_VERSION(2, 0, 0), sizeof(abi_header_t)));
    assert(!sdk::header_compatible(header, version, sizeof(abi_diagnostic_record_t) + 1));
    assert(sdk::status_text(ABI_STATUS_OK) == std::string_view("ok"));
    assert(sdk::status_text(static_cast<abi_status_t>(999)) == std::string_view("unknown status"));

    const auto error = sdk::make_error(ABI_STATUS_CORRUPT_DATA);
    assert(error.status == ABI_STATUS_CORRUPT_DATA);
    assert(error.message == std::string_view("corrupt data"));

    const sdk::Result<int> ok = 7;
    const sdk::Result<int> bad = std::unexpected(sdk::make_error(ABI_STATUS_INVALID_ARGUMENT));
    assert(ok.has_value() && *ok == 7);
    assert(!bad.has_value() && bad.error().status == ABI_STATUS_INVALID_ARGUMENT);

    abi_diagnostic_sink_t sink{};
    sink.header = sdk::make_header(version, sizeof(sink));
    sink.report = record_diagnostic;
    sdk::emit_diagnostic(&sink, ABI_SEVERITY_ERROR, ABI_STATUS_IO_ERROR, 7, "read failed");
    assert(g_reports == 1 && g_status == ABI_STATUS_IO_ERROR);
    sdk::emit_diagnostic(nullptr, ABI_SEVERITY_ERROR, ABI_STATUS_IO_ERROR, 7, "ignored");
    assert(g_reports == 1);

    std::printf("SDK_FACADE_OK header=%u/%u diagnostics=%d\n", header.abi_version, header.struct_size,
                g_reports);
    return 0;
}
