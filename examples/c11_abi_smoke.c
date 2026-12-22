/*
 * Minimal C11 smoke test linking against prebuilt libsph_shared.
 *
 * Build (Linux/macOS after extracting a Cuckoo Runtime release archive to $SDK):
 *   cc -std=c11 -I"$SDK/include" examples/c11_abi_smoke.c \
 *      -L"$SDK/lib" -Wl,-rpath,"$SDK/lib" -lsph_shared -o c11_abi_smoke
 *   ./c11_abi_smoke
 */
#include "sph/sph_format.h"
#include "sph/sph_runtime.h"

#include <stdio.h>

int main(void) {
    sph_session_config_t cfg;
    sph_session_config_init(&cfg);

    sph_session_config_v15_t cfg15;
    sph_session_config_v15_init(&cfg15);

    sph_asr_batch_options_v14_t bopts;
    sph_asr_batch_options_v14_init(&bopts);

    printf("Cuckoo Runtime C11 ABI OK: session_cfg=%u B, session_cfg_v15=%u B, asr_batch_opts=%u B\n",
           (unsigned)cfg.struct_size,
           (unsigned)cfg15.struct_size,
           (unsigned)bopts.struct_size);
    return 0;
}
