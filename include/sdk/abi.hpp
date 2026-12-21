#pragma once

/* Thin C++23 helpers over the C11 ABI primitives. This header never exposes
 * STL types across a C boundary; it only makes host-side call sites safer. */

#include <core/abi.h>

#include <cstddef>
#include <cstdint>
#include <expected>
#include <string_view>

namespace sdk
{
struct Error
{
    abi_status_t status = ABI_STATUS_INTERNAL_ERROR;
    std::string_view message{};
};

template <typename T> using Result = std::expected<T, Error>;

inline constexpr const char* status_text(abi_status_t status) noexcept
{
    switch (status)
    {
    case ABI_STATUS_OK:
        return "ok";
    case ABI_STATUS_INVALID_ARGUMENT:
        return "invalid argument";
    case ABI_STATUS_INVALID_STATE:
        return "invalid state";
    case ABI_STATUS_OUT_OF_MEMORY:
        return "out of memory";
    case ABI_STATUS_BUFFER_TOO_SMALL:
        return "buffer too small";
    case ABI_STATUS_NOT_FOUND:
        return "not found";
    case ABI_STATUS_IO_ERROR:
        return "io error";
    case ABI_STATUS_UNSUPPORTED:
        return "unsupported";
    case ABI_STATUS_CORRUPT_DATA:
        return "corrupt data";
    case ABI_STATUS_INTERNAL_ERROR:
        return "internal error";
    case ABI_STATUS_CANCELLED:
        return "cancelled";
    }
    return "unknown status";
}

inline constexpr abi_header_t make_header(std::uint32_t version, std::size_t size) noexcept
{
    return abi_header_t{version, static_cast<std::uint32_t>(size)};
}

template <typename Record> inline constexpr abi_header_t header_for(std::uint32_t version) noexcept
{
    return make_header(version, sizeof(Record));
}

inline bool header_compatible(const abi_header_t& header, std::uint32_t expected,
                              std::size_t minimum_size) noexcept
{
    return abi_header_compatible(&header, expected, static_cast<std::uint32_t>(minimum_size)) != 0;
}

inline Error make_error(abi_status_t status) noexcept
{
    return Error{status, status_text(status)};
}

inline void emit_diagnostic(const abi_diagnostic_sink_t* sink, abi_severity_t severity,
                            abi_status_t status, std::uint32_t module_id, std::string_view message,
                            std::uint64_t correlation_id = 0, const char* source_file = nullptr,
                            std::uint32_t source_line = 0) noexcept
{
    if (sink == nullptr || sink->report == nullptr)
    {
        return;
    }
    abi_diagnostic_record_t record{};
    record.header = make_header(ABI_MAKE_VERSION(1, 0, 0), sizeof(record));
    record.severity = severity;
    record.status = status;
    record.module_id = module_id;
    record.source_line = source_line;
    record.correlation_id = correlation_id;
    record.message = message.data();
    record.source_file = source_file;
    abi_diagnostic_emit(sink, &record);
}
} // namespace sdk
