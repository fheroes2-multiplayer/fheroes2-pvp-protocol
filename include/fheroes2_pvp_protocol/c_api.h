#pragma once

/* C-интерфейс кодека для вызова из других языков (P/Invoke). */

#include <stddef.h>
#include <stdint.h>

#if defined(FHEROES2_PVP_BUILD_SHARED)
#if defined(_WIN32)
#define FHEROES2_PVP_API __declspec(dllexport)
#else
#define FHEROES2_PVP_API __attribute__((visibility("default")))
#endif
#else
#define FHEROES2_PVP_API
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Значения входят в ABI, менять их нельзя. */
#define FHEROES2_PVP_OK 0
#define FHEROES2_PVP_INVALID_ARGUMENT 1
#define FHEROES2_PVP_BUFFER_TOO_SMALL 2
#define FHEROES2_PVP_PAYLOAD_TOO_LARGE 3
#define FHEROES2_PVP_UNKNOWN_TYPE 4

FHEROES2_PVP_API uint16_t fheroes2_pvp_protocol_version(void);
FHEROES2_PVP_API uint32_t fheroes2_pvp_header_size(void);
FHEROES2_PVP_API uint32_t fheroes2_pvp_max_payload_size(void);

/* Пишет в out рамку [4 байта длины big-endian][1 байт типа][тело].
 * payload может быть NULL при payload_size == 0. */
FHEROES2_PVP_API int32_t fheroes2_pvp_encode_packet(uint8_t type, const uint8_t* payload, size_t payload_size,
                                                    uint8_t* out, size_t out_size, size_t* written);

/* Разбирает заголовок. BUFFER_TOO_SMALL означает, что получено меньше байт, чем занимает заголовок. */
FHEROES2_PVP_API int32_t fheroes2_pvp_decode_header(const uint8_t* data, size_t size, uint32_t* payload_length,
                                                    uint8_t* type);

#ifdef __cplusplus
}
#endif
