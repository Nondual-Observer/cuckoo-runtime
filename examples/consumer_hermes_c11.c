/*
 * packaging/consumer_test/consumer_hermes_c11.c — Installed Hermes v3 C11 Consumer
 * ================================================================================
 * Cuckoo Non-Commercial Research License v1.0 (see LICENSE in repository root).
 * No patent license is granted for commercial use.
 * Pending RU Patent Applications (FIPS): 2026137954, 2026137952, 2026138012,
 * 2026138010, 2026138007, 2026138397.
 */

#include <sph/sph_format.h>
#include <sph/sph_reader.h>
#include <sph/sph_runtime.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint8_t* d; size_t len; size_t cap; } cbuf_t;

static int cb_grow(cbuf_t* b, size_t n) {
    size_t nc;
    uint8_t* p;
    if (b->len + n <= b->cap) { return 1; }
    nc = b->cap ? b->cap : 512U;
    while (nc < b->len + n) { nc *= 2U; }
    p = (uint8_t*)realloc(b->d, nc);
    if (!p) { return 0; }
    b->d = p; b->cap = nc;
    return 1;
}
static void cb_u8(cbuf_t* b, uint8_t v) { if (cb_grow(b, 1U)) { b->d[b->len++] = v; } }
static void cb_raw(cbuf_t* b, const void* s, size_t n) {
    if (cb_grow(b, n)) { memcpy(b->d + b->len, s, n); b->len += n; }
}
static void cb_head(cbuf_t* b, uint8_t maj, uint64_t v) {
    const uint8_t m = (uint8_t)(maj << 5U);
    if (v < 24ULL) {
        cb_u8(b, (uint8_t)(m | (uint8_t)v));
    } else if (v <= 0xFFULL) {
        cb_u8(b, (uint8_t)(m | 24U)); cb_u8(b, (uint8_t)v);
    } else if (v <= 0xFFFFULL) {
        uint8_t t[2]; t[0] = (uint8_t)(v >> 8U); t[1] = (uint8_t)v;
        cb_u8(b, (uint8_t)(m | 25U)); cb_raw(b, t, 2U);
    } else {
        uint8_t t[4];
        t[0] = (uint8_t)(v >> 24U); t[1] = (uint8_t)(v >> 16U);
        t[2] = (uint8_t)(v >> 8U);  t[3] = (uint8_t)v;
        cb_u8(b, (uint8_t)(m | 26U)); cb_raw(b, t, 4U);
    }
}
static void cb_u(cbuf_t* b, uint64_t v) { cb_head(b, 0U, v); }
static void cb_a(cbuf_t* b, uint64_t n) { cb_head(b, 4U, n); }
static void cb_m(cbuf_t* b, uint64_t n) { cb_head(b, 5U, n); }
static void cb_t(cbuf_t* b, const char* s) {
    const size_t n = strlen(s); cb_head(b, 3U, (uint64_t)n); cb_raw(b, s, n);
}
static void cb_f16(cbuf_t* b, uint16_t bits) {
    uint8_t t[3]; t[0] = 0xF9U; t[1] = (uint8_t)(bits >> 8U); t[2] = (uint8_t)bits;
    cb_raw(b, t, 3U);
}
static size_t align64(size_t x) { return (x + 63U) & ~((size_t)63U); }

static void cb_emit_tv(cbuf_t* b, uint32_t id, const char* nm, uint32_t rk,
                       uint64_t d0, uint64_t d1, uint64_t off, uint64_t nb) {
    cb_m(b, 12U);
    cb_t(b, "id");            cb_u(b, id);
    cb_t(b, "name");          cb_t(b, nm);
    cb_t(b, "shape");         cb_a(b, rk); cb_u(b, d0); if (rk == 2U) { cb_u(b, d1); }
    cb_t(b, "nbytes");        cb_u(b, nb);
    cb_t(b, "strides");       cb_a(b, rk);
    if (rk == 2U) { cb_u(b, d1); cb_u(b, 1U); } else { cb_u(b, 1U); }
    cb_t(b, "codec_id");      cb_u(b, SPH_CODEC_RAW);
    cb_t(b, "executable");    cb_u8(b, 0xF5U);
    cb_t(b, "storage_id");    cb_u(b, 0U);
    cb_t(b, "block_shape");   cb_a(b, rk); cb_u(b, d0); if (rk == 2U) { cb_u(b, d1); }
    cb_t(b, "byte_offset");   cb_u(b, off);
    cb_t(b, "transform_id");  cb_u(b, 0U);
    cb_t(b, "logical_dtype"); cb_u(b, SPH_DTYPE_FP32);
}

static uint8_t* pack_hermes_img(const uint8_t* const sp[4], const size_t sl[4], size_t* out_len) {
    const uint32_t st[4] = {
        SPH_SEC_MODEL_MANIFEST, SPH_SEC_ARCH_CONFIG, SPH_SEC_TENSOR_INDEX, SPH_SEC_TENSOR_DATA
    };
    const uint64_t sf[4] = {0x9ULL, 0x9ULL, 0x9ULL, 0x1ULL};
    sph_file_header_t hdr;
    sph_section_entry_t dir[4];
    size_t i, cur = 128U + 4U * 80U;
    uint8_t *img = NULL, *auth = NULL;
    memset(dir, 0, sizeof(dir));
    for (i = 0U; i < 4U; ++i) {
        cur = align64(cur);
        dir[i].section_type = st[i]; dir[i].schema_version = 1U;
        dir[i].checksum_alg = SPH_CHECKSUM_BLAKE3_256; dir[i].flags = sf[i];
        dir[i].file_offset = (uint64_t)cur; dir[i].stored_bytes = (uint64_t)sl[i];
        dir[i].uncompressed_bytes = (uint64_t)sl[i]; dir[i].alignment = 64U;
        sph_blake3_256(sp[i], sl[i], dir[i].digest);
        cur += sl[i];
    }
    cur = align64(cur);
    img = (uint8_t*)calloc(1U, cur); auth = (uint8_t*)malloc(96U + 4U * 80U);
    if (img && auth) {
        memset(&hdr, 0, sizeof(hdr)); memcpy(hdr.magic, "SPHUNIF", 8U);
        hdr.major_version = 1U; hdr.header_size = 128U; hdr.file_size = (uint64_t)cur;
        hdr.directory_offset = 128U; hdr.directory_count = 4U;
        hdr.directory_entry_size = 80U; hdr.shard_count = 1U;
        for (i = 0U; i < 16U; ++i) {
            hdr.model_uuid[i] = (uint8_t)(0x31U + i); hdr.file_uuid[i] = (uint8_t)(0x51U + i);
        }
        memcpy(img, &hdr, sizeof(hdr)); memcpy(img + 128U, dir, sizeof(dir));
        for (i = 0U; i < 4U; ++i) { memcpy(img + (size_t)dir[i].file_offset, sp[i], sl[i]); }
        memcpy(auth, img, 96U); memcpy(auth + 96U, img + 128U, 4U * 80U);
        sph_blake3_256(auth, 96U + 4U * 80U, img + 96U);
        *out_len = cur;
    } else {
        free(img); img = NULL;
    }
    free(auth);
    return img;
}

static uint8_t* build_hermes_unified(size_t* out_len) {
    static const char* const kNm[12] = {
        "embed_tokens", "lm_head", "final_norm", "layers.0.in_norm", "layers.0.post_norm",
        "layers.0.q_proj", "layers.0.k_proj", "layers.0.v_proj", "layers.0.o_proj",
        "layers.0.gate_proj", "layers.0.up_proj", "layers.0.down_proj"
    };
    const uint32_t rk[12] = {2U, 2U, 1U, 1U, 1U, 2U, 2U, 2U, 2U, 2U, 2U, 2U};
    const uint64_t d0[12] = {8U, 8U, 64U, 64U, 64U, 64U, 64U, 64U, 64U, 64U, 64U, 64U};
    const uint64_t d1[12] = {64U, 64U, 1U, 1U, 1U, 64U, 64U, 64U, 64U, 64U, 64U, 64U};
    cbuf_t sm = {0}, sc = {0}, sx = {0};
    size_t offs[12], nbs[12], td_sz = 0U, i, j, sl[4];
    uint8_t *tdata = NULL, *img = NULL;
    const uint8_t* sp[4];

    for (i = 0U; i < 12U; ++i) {
        offs[i] = td_sz; nbs[i] = (size_t)(d0[i] * d1[i] * 4ULL); td_sz = align64(td_sz + nbs[i]);
    }
    tdata = (uint8_t*)calloc(1U, td_sz);
    if (!tdata) { return NULL; }
    for (i = 0U; i < 12U; ++i) {
        float* fp = (float*)(void*)(tdata + offs[i]);
        for (j = 0U; j < nbs[i] / 4U; ++j) {
            fp[j] = (rk[i] == 1U) ? 1.0f : (float)((int)((i * 13U + j * 7U) % 17U) - 8) * 0.015625f;
        }
    }
    cb_m(&sm, 4U); cb_t(&sm, "schema"); cb_u(&sm, 1U); cb_t(&sm, "arch_id"); cb_t(&sm, "hermes_gqa_v3");
    cb_t(&sm, "package_name"); cb_t(&sm, "hermes-c11-smoke"); cb_t(&sm, "format_profile"); cb_t(&sm, "sph_unified_v1");
    cb_m(&sc, 4U); cb_t(&sc, "layers"); cb_a(&sc, 1U); cb_m(&sc, 3U);
      cb_t(&sc, "attention"); cb_m(&sc, 2U); cb_t(&sc, "mask"); cb_t(&sc, "full");
      cb_t(&sc, "softmax_scale"); cb_f16(&sc, 0x3000U);
      cb_t(&sc, "layer_idx"); cb_u(&sc, 0U); cb_t(&sc, "block_kind"); cb_t(&sc, "gqa_swiglu");
    cb_t(&sc, "schema"); cb_u(&sc, 1U); cb_t(&sc, "arch_id"); cb_t(&sc, "hermes_gqa_v3");
    cb_t(&sc, "globals"); cb_m(&sc, 9U); cb_t(&sc, "d_ffn"); cb_u(&sc, 64U); cb_t(&sc, "d_model"); cb_u(&sc, 64U);
      cb_t(&sc, "rms_eps"); cb_f16(&sc, 0x1400U); cb_t(&sc, "head_dim"); cb_u(&sc, 64U);
      cb_t(&sc, "n_q_heads"); cb_u(&sc, 1U); cb_t(&sc, "n_kv_heads"); cb_u(&sc, 1U);
      cb_t(&sc, "num_layers"); cb_u(&sc, 1U); cb_t(&sc, "rope_theta"); cb_u(&sc, 10000U);
      cb_t(&sc, "vocab_size"); cb_u(&sc, 8U);
    cb_m(&sx, 3U); cb_t(&sx, "schema"); cb_u(&sx, 1U); cb_t(&sx, "tensor_views"); cb_a(&sx, 12U);
    for (i = 0U; i < 12U; ++i) {
        cb_emit_tv(&sx, (uint32_t)i, kNm[i], rk[i], d0[i], d1[i], offs[i], nbs[i]);
    }
    cb_t(&sx, "storage_objects"); cb_a(&sx, 1U); cb_m(&sx, 5U);
      cb_t(&sx, "id"); cb_u(&sx, 0U); cb_t(&sx, "kind"); cb_t(&sx, "standard");
      cb_t(&sx, "nbytes"); cb_u(&sx, (uint64_t)td_sz); cb_t(&sx, "offset"); cb_u(&sx, 0U);
      cb_t(&sx, "alignment"); cb_u(&sx, 64U);
    sp[0] = sm.d; sl[0] = sm.len; sp[1] = sc.d; sl[1] = sc.len;
    sp[2] = sx.d; sl[2] = sx.len; sp[3] = tdata; sl[3] = td_sz;
    img = pack_hermes_img(sp, sl, out_len);
    free(tdata); free(sm.d); free(sc.d); free(sx.d);
    return img;
}

int main(void) {
    size_t img_len = 0U, i;
    uint8_t* img = build_hermes_unified(&img_len);
    sph_runtime_model_t* model = NULL;
    sph_runtime_session_t* sess = NULL;
    sph_session_config_t cfg;
    sph_gpu_session_options_v12_t gopts;
    sph_moe_stream_options_v13_t mopts;
    sph_session_config_v12c_t v12c;
    sph_session_config_v15_t v15;
    sph_error_t err;
    const uint32_t toks[2] = {1U, 3U};
    float logits[8];
    double sum_abs = 0.0;
    sph_status_t st;

    if (!img) { fprintf(stderr, "[FAIL] alloc hermes container\n"); return 1; }
    sph_error_init(&err);
    st = sph_runtime_model_open_memory(img, img_len, NULL, &model, &err);
    if (st != SPH_OK || !model) {
        fprintf(stderr, "[FAIL] open_memory hermes_gqa_v3 st=%u\n", (unsigned)st);
        free(img); return 2;
    }
    sph_session_config_init(&cfg);
    cfg.max_seq = 16U; cfg.max_batch_tokens = 4U;
    sph_gpu_session_options_v12_init(&gopts);
    sph_moe_stream_options_v13_init(&mopts);
    sph_session_config_v12c_init(&v12c);
    sph_session_config_v15_init(&v15);
    st = sph_runtime_session_create_v15(
        model, &cfg, &gopts, NULL, &v12c, &mopts, &v15, &sess, &err);
    if (st != SPH_OK || !sess) {
        fprintf(stderr, "[FAIL] session_create_v15 st=%u\n", (unsigned)st);
        sph_runtime_model_close(model); free(img); return 3;
    }
    st = sph_runtime_eval_tokens(sess, toks, 2U, logits, 8U, &err);
    if (st != SPH_OK) {
        fprintf(stderr, "[FAIL] eval_tokens st=%u\n", (unsigned)st);
        sph_runtime_session_destroy(sess); sph_runtime_model_close(model); free(img); return 4;
    }
    for (i = 0U; i < 8U; ++i) {
        if (!isfinite(logits[i])) {
            fprintf(stderr, "[FAIL] non-finite logit[%zu]\n", i);
            sph_runtime_session_destroy(sess); sph_runtime_model_close(model); free(img); return 5;
        }
        sum_abs += fabs((double)logits[i]);
    }
    if (sum_abs <= 0.0) {
        fprintf(stderr, "[FAIL] degenerate all-zero logits\n");
        sph_runtime_session_destroy(sess); sph_runtime_model_close(model); free(img); return 6;
    }
    sph_runtime_session_destroy(sess);
    sph_runtime_model_close(model);
    free(img);
    printf("consumer_hermes_c11: PASS (hermes_gqa_v3 auto-reg, sum_abs=%.6f)\n", sum_abs);
    return 0;
}
