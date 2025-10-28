/*
 * Copyright (c) 2023-2025 SMARTX
 * All rights reserved.
 */

#ifndef SRC_INCLUDE_LIBZBS_V2_H_
#define SRC_INCLUDE_LIBZBS_V2_H_

#include "zbs/libzbs.h"

#ifdef LIBZBS_BUILDING
#pragma GCC visibility push(default)
#endif

#ifdef __cplusplus
extern "C" {
#endif

enum {
    ZIO_OP_NOP,
    ZIO_OP_READ,
    ZIO_OP_WRITE,
    ZIO_OP_WRITE_ZEROES,
    ZIO_OP_CAW,
    ZIO_OP_UNMAP,
    ZIO_OP_READOUT,
    ZIO_OP_WRITEOUT,
    ZIO_OP_RESET,
    ZIO_OP_ABORT_CONN,
    ZIO_OP_ABORT_CMD,
    ZIO_OP_LAST,
};

typedef struct zbs_volume_properties {
    char product_name[ZBS_MAX_LUN_PRODUCT_NAME_LEN];
    char vendor[ZBS_MAX_LUN_VENDOR_LEN];
    char serial[ZBS_UUID_LEN];
    char wwn[ZBS_MAX_LUN_WWN_LEN];
} zbs_volume_properties_t;

typedef struct zbs_volume_v2 {
    char name[ZBS_MAX_NAMELEN + 1];        /**< Name of the volume. */
    char description[ZBS_MAX_DESCLEN + 1]; /**< Description of the volume. */
    zbs_uuid_t uuid;                       /**< UUID of the volume. */
    struct timespec created_time;          /**< Time when the volume was created. */
    uint64_t size;                         /**< Size of the volume in bytes. */
    char id[ZBS_UUID_LEN];                 /**< UUID of the volume. */
    char parent_id[ZBS_UUID_LEN];          /**< UUID of the parent volume, if any. */
    uint32_t block_size;                   /**< Block size of the volume. */
    uint32_t replica_num;                  /**< Number of replicas for the volume. */
    int thin_provision;                    /**< Flag indicating if thin provisioning is enabled for the volume. */
    int read_only;                         /**< Flag indicating if the volume is read-only. */
    volume_status_t status;                /**< Status of the volume.(Deprecated) */
    uint64_t allocated_bytes;              /**< Number of bytes allocated on the volume. */
    uint64_t chunk_instances_bits;         /**< The bits of chunk instances. */
    uint32_t stripe_num;                   /**< Stripe number of the volume. */
    uint32_t stripe_size;                  /**< Stripe size of the volume. */
    zbs_volume_properties_t properties;    /**< User-customizable properties of the volume. */
} zbs_volume_v2_t;

typedef struct {
    int8_t ids[ZBS_MAX_CHUNK_INSTANCES_NUM];
    uint8_t valid_ids_count;
    uint8_t stripe_size_bits;
    uint8_t stripe_num_bits;
} instance_candidates_t;

struct zio {
    const zbs_uuid_t* volume_id;  // 8 bytes.
    uint64_t offset;              // 8 bytes.
    uint64_t conn_id;             // 8 bytes.
    uint64_t cmd_tag;             // 8 bytes.
    zbs_cb_t cb;                  // 8 bytes.
    void* cb_data;                // 8 bytes.
    uint32_t len;                 // 4 bytes.

    uint16_t iovcnt;
    uint16_t iovcnt2;  // just for compare_and_write.
    struct iovec iov;  // 16 bytes.
    struct iovec* iovs;
    struct iovec* iovs2;  // just for compare_and_write.

    instance_candidates_t instance_candidates;
    uint8_t opcode;  // 1 byte.
    bool timeout;

    struct io_option option;
    struct io_desc desc;

    void* wbuf_owner;  // used in writeout(for iSCSI and NFS)
};

inline void zio_prep_readout(struct zio* zbs_io, const zbs_uuid_t* volume_id, void* buf, uint64_t offset, uint32_t len,
                             instance_candidates_t candidates, zbs_cb_t cb, void* cb_data) {
    zbs_io->opcode = ZIO_OP_READOUT;
    zbs_io->volume_id = volume_id;
    zbs_io->iov.iov_base = buf;
    zbs_io->iov.iov_len = len;
    zbs_io->iovs = &zbs_io->iov;
    zbs_io->iovcnt = 1;
    zbs_io->offset = offset;
    zbs_io->len = len;
    zbs_io->instance_candidates = candidates;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
}

inline void zio_prep_writeout(struct zio* zbs_io, const zbs_uuid_t* volume_id, void* buf, uint64_t offset, uint32_t len,
                              instance_candidates_t candidates, zbs_cb_t cb, void* cb_data, void* wbuf_owner) {
    zbs_io->opcode = ZIO_OP_WRITEOUT;
    zbs_io->volume_id = volume_id;
    zbs_io->iov.iov_base = buf;
    zbs_io->iov.iov_len = len;
    zbs_io->iovs = &zbs_io->iov;
    zbs_io->iovcnt = 1;
    zbs_io->offset = offset;
    zbs_io->len = len;
    zbs_io->instance_candidates = candidates;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
    zbs_io->wbuf_owner = wbuf_owner;
}

inline void zio_prep_write_same(struct zio* zbs_io, const zbs_uuid_t* volume_id, uint64_t offset, uint32_t len) {
    // The origin zio will not be submitted in iSCSI write same(just using to record some info for logging),
    // so we set the opcode as ZIO_OP_NOP here.
    zbs_io->opcode = ZIO_OP_NOP;
    zbs_io->volume_id = volume_id;
    zbs_io->offset = offset;
    zbs_io->len = len;
}

inline void zio_prep_compare_and_write(struct zio* zbs_io, const zbs_uuid_t* volume_id, void* write_buf,
                                       uint64_t offset, uint32_t len, struct iovec* compare_iov, int compare_iovcnt,
                                       instance_candidates_t candidates, zbs_cb_t cb, void* cb_data) {
    zbs_io->opcode = ZIO_OP_CAW;
    zbs_io->volume_id = volume_id;
    zbs_io->iov.iov_base = write_buf;
    zbs_io->iov.iov_len = len;
    zbs_io->iovs = &zbs_io->iov;
    zbs_io->iovcnt = 1;
    zbs_io->iovs2 = compare_iov;
    zbs_io->iovcnt2 = compare_iovcnt;
    zbs_io->offset = offset;
    zbs_io->len = len;
    zbs_io->instance_candidates = candidates;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
}

inline void zio_prep_rwv(uint8_t op, struct zio* zbs_io, const zbs_uuid_t* volume_id, struct iovec* iov, int iovcnt,
                         uint64_t offset, uint32_t len, instance_candidates_t candidates, zbs_cb_t cb, void* cb_data) {
    zbs_io->opcode = op;
    zbs_io->volume_id = volume_id;
    zbs_io->iovs = iov;
    zbs_io->iovcnt = iovcnt;
    zbs_io->offset = offset;
    zbs_io->len = len;
    zbs_io->instance_candidates = candidates;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
}

inline void zio_prep_comparev_and_writev(struct zio* zbs_io, const zbs_uuid_t* volume_id, uint64_t offset, uint32_t len,
                                         struct iovec* iov, int iovcnt, struct iovec* compare_iov, int compare_iovcnt,
                                         instance_candidates_t candidates, zbs_cb_t cb, void* cb_data) {
    zbs_io->opcode = ZIO_OP_CAW;
    zbs_io->volume_id = volume_id;
    zbs_io->iovs = iov;
    zbs_io->iovcnt = iovcnt;
    zbs_io->iovs2 = compare_iov;
    zbs_io->iovcnt2 = compare_iovcnt;
    zbs_io->offset = offset;
    zbs_io->len = len;
    zbs_io->instance_candidates = candidates;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
}

inline void zio_prep_unmap(struct zio* zbs_io, const zbs_uuid_t* volume_id, uint64_t offset, uint32_t len,
                           instance_candidates_t candidates, zbs_cb_t cb, void* cb_data) {
    zbs_io->opcode = ZIO_OP_UNMAP;
    zbs_io->volume_id = volume_id;
    zbs_io->offset = offset;
    zbs_io->len = len;
    zbs_io->instance_candidates = candidates;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
}

inline void zio_prep_reset(struct zio* zbs_io, const zbs_uuid_t* volume_id, bool timeout, zbs_cb_t cb, void* cb_data) {
    zbs_io->opcode = ZIO_OP_RESET;
    zbs_io->volume_id = volume_id;
    zbs_io->timeout = timeout;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
}

inline void zio_prep_abort_conn(struct zio* zbs_io, uint64_t conn_id, zbs_cb_t cb, void* cb_data) {
    zbs_io->opcode = ZIO_OP_ABORT_CONN;
    zbs_io->conn_id = conn_id;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
}

inline void zio_prep_abort_cmd(struct zio* zbs_io, const zbs_uuid_t* volume_id, uint64_t cmd_tag, zbs_cb_t cb,
                               void* cb_data) {
    zbs_io->opcode = ZIO_OP_ABORT_CMD;
    zbs_io->volume_id = volume_id;
    zbs_io->timeout = true;
    zbs_io->cmd_tag = cmd_tag;
    zbs_io->cb = cb;
    zbs_io->cb_data = cb_data;
}

// ======= V2 async api

/*
 * Create zbs context to integrated with 3rd application
 * @param hosts
 *  zookeeper hosts of zbs cluster
 * @return
 *  zbs ctx pointer, if = null means failure.
 * */
zbs_t zbs_create_v2(const char* hosts, int timeout_ms);

void zbs_io_submit_v2(zbs_t zbs, struct zio* zio);

int zbs_pool_get_by_name_async_v2(zbs_t zbs, const char* name, zbs_pool_t* zbs_pool, zbs_cb_t cb, void* cb_data);

int zbs_volume_get_by_name_async_v2(zbs_t zbs, const char* pool_name, const char* volume_name,
                                    zbs_volume_v2_t* zbs_volume, zbs_cb_t cb, void* cb_data);

int zbs_volume_get_by_id_async_v2(zbs_t zbs, zbs_uuid_t volume_id, zbs_volume_v2_t* zbs_volume, zbs_cb_t cb,
                                  void* cb_data);

int zbs_volume_get_by_lun_id_async_v2(zbs_t zbs, uint32_t lun_id, const char* target_name, zbs_volume_v2_t* volume,
                                      zbs_cb_t cb, void* cb_data);

void zbs_destroy_v2(zbs_t zbs);

int zbs_poll_v2(zbs_t zbs);

// ======= V2 sync api
int zbs_pool_get_by_name_v2(zbs_t zbs, const char* name, zbs_pool_t* zbs_pool);
int zbs_volume_get_by_name_v2(zbs_t zbs, const char* pool_name, const char* volume_name, zbs_volume_v2_t* zbs_volume);
int zbs_volume_get_by_id_v2(zbs_t zbs, const char* volume_id, zbs_volume_v2_t* zbs_volume);
int zbs_volume_get_by_lun_id_v2(zbs_t zbs, uint32_t lun_id, const char* target_name, zbs_volume_v2_t* zbs_volume);

#ifdef __cplusplus
}
#endif

#ifdef LIBZBS_BUILDING
#pragma GCC visibility pop
#endif

#endif
