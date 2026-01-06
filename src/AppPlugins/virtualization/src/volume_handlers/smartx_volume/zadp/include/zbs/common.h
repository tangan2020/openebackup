/*
 * Copyright (c) 2013-2025 SMARTX
 * All rights reserved.
 */

#ifndef SRC_INCLUDE_ZBS_COMMON_H_
#define SRC_INCLUDE_ZBS_COMMON_H_

#include <inttypes.h>
#include <sys/uio.h>  // for struct iov.

/* TODO we can increase these limits */
#define ZBS_API_VERSION 1
#define ZBS_MAX_NAMELEN 255
#define ZBS_MAX_DESCLEN 256
#define ZBS_UUID_LEN 37
#define ZBS_NFS_INODE_DEFAULT_MODE (0600)
#define ZBS_MAX_CHUNK_INSTANCES_NUM 4
#define ZBS_MAX_LUN_PRODUCT_NAME_LEN 17
#define ZBS_MAX_LUN_VENDOR_LEN 9
#define ZBS_MAX_LUN_WWN_LEN 19

#ifdef LIBZBS_BUILDING
#pragma GCC visibility push(default)
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define ZBS_HOST_NQN_MAX_LEN 256
#define ZBS_VM_UUID_MAX_LEN ZBS_HOST_NQN_MAX_LEN

enum zbs_io_desc_type { IO_DESC_TYPE_NVMF_TCP = 1, IO_DESC_TYPE_NVMF_RDMA = 2, IO_DESC_TYPE_VHOST = 3 };

union io_attr_t {
    uint32_t rep;

    // this attr is used by EC. This field contains the bitmap of the updating data blocks of a block update IO.
    // we only support max 24 shards (kMaxIOECShardNum), so 32-bit is enough.
    uint32_t ec_bitmap;
};

typedef uint8_t cid_t;
typedef __uint128_t zbs_uuid_t;

struct io_option {
    uint32_t flags;
    cid_t preferred_cid;
    uint8_t return_not_alloc : 1;
    uint8_t resize : 1;
    uint8_t return_when_session_expire : 1;
    uint8_t _pad : 5;
};

struct io_desc {
    union {
        const char* hostnqn;
        const char* vm_uuid;
    };
    enum zbs_io_desc_type type;
    bool need_auth;
};

#ifdef __cplusplus
}
#endif

#ifdef LIBZBS_BUILDING
#pragma GCC visibility pop
#endif

#endif    // SRC_INCLUDE_ZBS_COMMON_H_
