/*
 * Copyright (c) 2013-2024 SMARTX
 * All rights reserved.
 */

#ifndef SRC_INCLUDE_ZBS_LIBZBS_H_
#define SRC_INCLUDE_ZBS_LIBZBS_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>

#include "common.h"

#ifdef LIBZBS_BUILDING
#pragma GCC visibility push(default)
#endif

#ifdef __cplusplus
extern "C" {
#endif

extern const int LIBZBS_LOG_INFO, LIBZBS_LOG_WARNING, LIBZBS_LOG_ERROR, LIBZBS_LOG_FATAL;

typedef void* zbs_t;

typedef enum volume_status {
    VOLUME_OFFLINE = 0,
    VOLUME_ONLINE = 1,
    VOLUME_MOUNTED = 2,
    VOLUME_BROKEN = 3,
    VOLUME_CLONING = 4,
    VOLUME_CLONE_FAILED = 5
} volume_status_t;

/**
 * @brief Structure representing the version information of libzbs.
 *
 * This structure contains the major version, minor version, update version,
 * extra version information, and the full version string of libzbs.
 */
typedef struct libzbs_version {
    const char* major_version;  /**< Major version number, e.g., "1" */
    const char* minor_version;  /**< Minor version number, e.g., "2" */
    const char* update_version; /**< Update version number, e.g., "3" */
    const char* extra_version;  /**< Extra version information, e.g., "beta" */
    const char* version_string; /**< Full version string, e.g., "1.2.3-beta" */
} libzbs_version_t;

/** @defgroup zbs_structs
 *  @brief ZBS structs definition
 */

/**
 * @brief Structure to describe a ZBS Volume.
 * @ingroup zbs_structs
 */
typedef struct zbs_volume {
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
} zbs_volume_t;

/**
 * @brief Structure to describe a snapshot.
 * @ingroup zbs_structs
 */
typedef struct zbs_snapshot {
    char name[ZBS_MAX_NAMELEN + 1];        /**< Name of the snapshot. */
    char description[ZBS_MAX_DESCLEN + 1]; /**< Description of the snapshot. */
    struct timespec created_time;          /**< Time when the snapshot was created. */
    uint64_t size;                         /**< Size of the snapshot in bytes. */
    char id[ZBS_UUID_LEN];                 /**< UUID of the snapshot. */
    char parent_id[ZBS_UUID_LEN];          /**< UUID of the parent snapshot or volume. */
    uint32_t block_size;                   /**< Block size of the snapshot. */
    uint32_t replica_num;                  /**< Number of replicas for the snapshot. */
    int thin_provision;                    /**< Flag indicating if thin provisioning is enabled for the snapshot. */
    int read_only;                         /**< Flag indicating if the snapshot is read-only. */
    volume_status_t status;                /**< Status of the snapshot. */
    uint64_t allocated_bytes;              /**< Number of bytes allocated on the snapshot. */
    char pool_id[ZBS_UUID_LEN];            /**< UUID of the pool to which the snapshot belongs. */
} zbs_snapshot_t;

/**
 * @brief Structure to describe a physical extent(PExtent).
 * @ingroup zbs_structs
 */
typedef struct zbs_pextent {
    uint32_t pid;      /**< ID of the PExtent. */
    uint32_t location; /**< Location of the PExtent, each lower 8-bit encodes a Chunk ID. */
} zbs_pextent_t;

/**
 * @brief Structure to describe a cluster summary, all space data are in bytes.
 * @ingroup zbs_structs
 */
typedef struct zbs_cluster_summary {
    uint64_t total_data_capacity;    /**< Total data capacity of the cluster. */
    uint64_t valid_data_space;       /**< Amount of valid data space in the cluster. */
    uint64_t provisioned_data_space; /**< Amount of provisioned data space in the cluster. */
    uint64_t used_data_space;        /**< Amount of used data space in the cluster. */
    uint64_t total_cache_capacity;   /**< Total cache capacity of the cluster. */
    uint64_t used_cache_space;       /**< Amount of used cache space in the cluster. */
    uint64_t dirty_cache_space;      /**< Amount of dirty cache space in the cluster. */
    uint64_t failure_data_space;     /**< Amount of data space in the cluster affected by failure. */
    uint64_t failure_cache_space;    /**< Amount of cache space in the cluster affected by failure. */
} zbs_cluster_summary_t;

/**
 * @brief Structure to describe a LUN.
 * @ingroup zbs_structs
 */
typedef struct zbs_lun {
    uint64_t size;                  /**< Size of the LUN in bytes. */
    char name[ZBS_MAX_NAMELEN + 1]; /**< Name of the LUN. */
    char desc[ZBS_MAX_DESCLEN + 1]; /**< Description of the LUN. */
    uint32_t replica_num;           /**< Number of replicas for the LUN. */
    bool thin_provision;            /**< Flag indicating if thin provisioning is enabled for the LUN. */
    char* allowed_initiators;       /**< List of allowed initiators for accessing the LUN. */
    bool single_access;             /**< Flag indicating if the LUN allows only a single access at a time. */
    uint32_t lun_id;                /**< The id for the LUN. */
    char pool_id[ZBS_UUID_LEN];     /**< UUID of the pool to which the LUN belongs, related to a target. */
    char volume_id[ZBS_UUID_LEN];   /**< UUID of the volume associated with the LUN. */
} zbs_lun_t;

/**
 * @brief Structure to describe a target.
 * @ingroup zbs_structs
 */
typedef struct zbs_target {
    char name[ZBS_MAX_NAMELEN + 1]; /**< Name of the target. */
    char id[ZBS_UUID_LEN];          /**< UUID of the target. */
} zbs_target_t;

/**
 * @brief Structure to describe a pool.
 * @ingroup zbs_structs
 */
typedef struct zbs_pool {
    char name[ZBS_MAX_NAMELEN + 1]; /**< Name of the pool. */
    char id[ZBS_UUID_LEN];          /**< UUID of the pool. */
    struct timespec created_time;   /**< Time when the pool was created. */
    uint32_t replica_num;           /**< Number of replicas for the pool. */
    int thin_provision;             /**< Flag indicating if thin provisioning is enabled for the pool. */
} zbs_pool_t;

typedef enum zbs_error_code {
    LIBZBS_EOK = 0,
    LIBZBS_EUNKNOWN = -100001,  // ==== common
    LIBZBS_EBadArgument = -100002,
    LIBZBS_ELevelDb = -100003,
    LIBZBS_EBoot = -100005,
    LIBZBS_EAgain = -100006,
    LIBZBS_EMaxLimit = -100007,
    LIBZBS_EOther = -100009,
    LIBZBS_EProto = -100010,
    LIBZBS_EAllocSpace = -100011,
    LIBZBS_ETimedOut = -100012,
    LIBZBS_EShutDown = -100013,
    LIBZBS_ENoSpace = -100014,
    LIBZBS_EProfiler = -100015,
    LIBZBS_EKilled = -100016,
    LIBZBS_ECGroup = -100017,
    LIBZBS_ENIOError = -100019,
    LIBZBS_ETimerFd = -100020,
    LIBZBS_EInvalidPath = -100021,
    LIBZBS_ENotSupport = -100022,
    LIBZBS_EAlreadyStarted = -100023,
    LIBZBS_EInvalidArgument = -100025,
    LIBZBS_EMock = -100026,
    LIBZBS_EAsyncEventQueue = -100027,
    LIBZBS_EBadHexFormat = -100028,
    LIBZBS_EBadLicense = -100029,
    LIBZBS_EBadKeyFile = -100030,
    LIBZBS_EBadSign = -100031,
    LIBZBS_EBlkDev = -100032,
    LIBZBS_EPythonException = -100033,
    LIBZBS_ELicenseNotPermitted = -100034,
    LIBZBS_ELicenseExpired = -100035,
    LIBZBS_ENotDir = -100036,
    LIBZBS_ENotEmpty = -100037,
    LIBZBS_EIsDir = -100038,
    LIBZBS_ENameTooLong = -100039,
    LIBZBS_ENameEmpty = -100040,
    LIBZBS_EFCNTL = -100041,
    LIBZBS_EHeapProfiler = -100042,
    LIBZBS_EOnlyOneChunkRemoving = -100043,
    LIBZBS_ENotImplemented = -100044,
    LIBZBS_EChunkNotFound = -100045,
    LIBZBS_EDBCorrupt = -100046,
    LIBZBS_EDBIOError = -100047,
    LIBZBS_ENoMemory = -100048,
    LIBZBS_ESPDK = -100049,
    LIBZBS_EQueueFull = -100050,
    LIBZBS_ESystemModeNotPermitted = -100051,
    LIBZBS_EBadHeaderFormat = -100101,  // ==== rpc common
    LIBZBS_EUnknownSeviceId = -100102,
    LIBZBS_EUnknownMethodId = -100103,
    LIBZBS_EBadMessageFormat = -100104,
    LIBZBS_ETooLargeMessage = -100105,
    LIBZBS_EUnknowMessageId = -100151,  // ==== rpc client
    LIBZBS_ERpcClientClosed = -100152,
    LIBZBS_EDuplicateMessageId = -100161,  // ==== proto async client
    LIBZBS_EAsyncServer = -100170,         // ==== async server
    LIBZBS_EDbNotOpen = -100201,           // ==== db
    LIBZBS_EConfigConflict = -100202,
    LIBZBS_ESocket = -100300,  // ==== socket
    LIBZBS_ESocketConnect = -100301,
    LIBZBS_ESocketBind = -100302,
    LIBZBS_ESocketListen = -100303,
    LIBZBS_ESocketAccept = -100304,
    LIBZBS_ESocketSelect = -100305,
    LIBZBS_ESocketClosed = -100306,
    LIBZBS_ESocketEOF = -100307,
    LIBZBS_ESocketPoll = -100308,
    LIBZBS_ESocketShutdown = -100309,
    LIBZBS_ESocketDisconnect = -100310,
    LIBZBS_EEpoll = -100320,  // ==== epoll
    LIBZBS_EEpollCtl = -100321,
    LIBZBS_EEpollTimerFd = -100322,
    LIBZBS_EEpollWait = -100323,
    LIBZBS_EEpollAlreadyExsist = -100324,
    LIBZBS_EEpollNotActive = -100325,
    LIBZBS_EEpollTooMuchYield = -100326,
    LIBZBS_EProtoAsyncClient = -100330,  // ==== other
    LIBZBS_EBadRequest = -100400,
    LIBZBS_EForbidden = -100403,
    LIBZBS_ENotFound = -100404,
    LIBZBS_EMethodNotAllowed = -100405,
    LIBZBS_EDuplicate = -100409,
    LIBZBS_EConnectError = -100420,
    LIBZBS_EChunksLessThanReplicas = -100421,
    LIBZBS_EChunkConnectUnavailable = -100422,
    LIBZBS_EChunksNotEnoughFreeSpace = -100423,
    LIBZBS_EInternalServerError = -100500,
    LIBZBS_EServiceUnavailable = -100503,
    LIBZBS_EZKConnectError = -100701,  // ==== consensus
    LIBZBS_EZKNoNode = -100702,
    LIBZBS_EZKError = -100703,
    LIBZBS_EZKStopped = -100704,
    LIBZBS_EZKSessionExpired = -100705,
    LIBZBS_EZKNodeExists = -100706,
    LIBZBS_EZKAPIError = -100707,
    LIBZBS_EZKInvalidCallback = -100708,
    LIBZBS_EBadNodeAddress = -100710,
    LIBZBS_EBadClusterStatus = -100711,
    LIBZBS_EZKAlreadyRegistered = -100712,
    LIBZBS_EInvalidDb = -100713,
    LIBZBS_EInvalidDbOp = -100714,
    LIBZBS_EZKCommit = -100715,
    LIBZBS_ENotInDbCluster = -100716,
    LIBZBS_ETooManyPendingJournals = -100717,
    LIBZBS_EBadElectionPathFound = -100718,
    LIBZBS_ENotLeader = -100719,
    LIBZBS_EDbReplay = -100720,
    LIBZBS_EDbClusterCommit = -100721,
    LIBZBS_EZKNotEmpty = -100722,
    LIBZBS_EBadZNodeVersion = -100723,
    LIBZBS_EIncompatibleZkJournal = -100724,
    LIBZBS_ESessionExpired = -100750,
    LIBZBS_EBadSessionEpoch = -100751,
    LIBZBS_ESessionReconnecting = -100752,
    LIBZBS_EZkMarshallingError = -100753,
    LIBZBS_EZkSystemError = -100754,
    LIBZBS_EOpen = -100901,  // ==== io
    LIBZBS_EIOVCountTooBig = -100903,
    LIBZBS_EDiskEOF = -100904,
    LIBZBS_EPathExist = -100905,
    LIBZBS_EPathNotFound = -100906,
    LIBZBS_EPathsRangeError = -100907,
    LIBZBS_EFillZero = -100908,
    LIBZBS_ECAWMiscompare = -100909,
    LIBZBS_ETooFewReplica = -100910,
    LIBZBS_EInvaildAccessPoint = -100911,
    LIBZBS_EDuringSpecialRecover = -100912,
    LIBZBS_EUnsupportedType = -100999,
    LIBZBS_EMetaCorrupt = -1001,  // ==== meta
    LIBZBS_EVolumeBroken = -1003,
    LIBZBS_ERecover = -1004,
    LIBZBS_ESnapshotNotHealthy = -1007,
    LIBZBS_EDumpMeta = -1008,
    LIBZBS_ENoCmdOwner = -1009,
    LIBZBS_ETooManyReplica = -1010,
    LIBZBS_EVolumeShrinked = -1011,
    LIBZBS_ELastReplica = -1012,
    LIBZBS_EModVerfMismatch = -1013,
    LIBZBS_EGuardCheck = -1014,
    LIBZBS_EUpgrade = -1015,
    LIBZBS_ERevokeLeaseFail = -1016,
    LIBZBS_EHasStoragePool = -1017,
    LIBZBS_EVolumeEOF = -1018,
    LIBZBS_ENoHeathyChunk = -1019,
    LIBZBS_EUpgradeTimeout = -1020,
    LIBZBS_EMetaRemoveSlowReplica = -1021,
    LIBZBS_ECNoVolume = -2001,  // ==== chunk
    LIBZBS_ECUnknowOpCode = -2004,
    LIBZBS_ECAllReplicaFail = -2005,
    LIBZBS_ECRejectRecover = -2006,
    LIBZBS_ECAllocExtent = -2009,
    LIBZBS_ECReadOnly = -2010,
    LIBZBS_ECBadLocationInfo = -2011,
    LIBZBS_ECSyncGeneration = -2013,
    LIBZBS_ECGenerationNotMatch = -2014,
    LIBZBS_ECRebalance = -2015,
    LIBZBS_ECBadExtentStatus = -2016,
    LIBZBS_EChunkDataChannelServer = -2020,
    LIBZBS_EPartitionWorker = -2021,
    LIBZBS_EOriginExtentBroken = -2022,
    LIBZBS_ENotOwner = -2023,
    LIBZBS_ENotAlloc = -2024,
    LIBZBS_ENoNeedRecover = -2025,
    LIBZBS_EMetaDisconnect = -2030,
    LIBZBS_EMetaAddReplica = -2031,
    LIBZBS_EMetaRemoveReplica = -2032,
    LIBZBS_EMetaReplaceReplica = -2033,
    LIBZBS_ELeaseExpired = -2034,
    LIBZBS_ENodeMonitorInit = -2035,
    LIBZBS_ENoStatInfo = -2036,
    LIBZBS_ELocalIOFull = -2037,
    LIBZBS_ELSMCanceled = -2038,
    LIBZBS_ELSMIOSlow = -2039,
    LIBZBS_ERetryImmediately = -2040,
    LIBZBS_ELSMInit = -3001,  // ==== lsm
    LIBZBS_EInvalidedChecksumType = -3006,
    LIBZBS_EChecksum = -3007,
    LIBZBS_EPartitionType = -3008,
    LIBZBS_EInvalidPartitionType = -3009,
    LIBZBS_EInvalidExtentStatus = -3010,
    LIBZBS_EIOQueueGet = -3011,
    LIBZBS_EIOQueuePut = -3012,
    LIBZBS_ENotFoundExtent = -3013,
    LIBZBS_EInvalidBIOCB = -3014,
    LIBZBS_EInvalidUIOCB = -3015,
    LIBZBS_EReadInvalid = -3016,
    LIBZBS_ENotEnoughPartitionSpace = -3017,
    LIBZBS_EThreadError = -3018,
    LIBZBS_EIOCTL = -3019,
    LIBZBS_EBadDevice = -3020,
    LIBZBS_EMount = -3021,
    LIBZBS_EFormat = -3022,
    LIBZBS_EExist = -3023,
    LIBZBS_EJournalBoundary = -3024,
    LIBZBS_EAllocateMem = -3025,
    LIBZBS_EReadSuperBlock = -3026,
    LIBZBS_EAllJournalsFull = -3027,
    LIBZBS_EReplayJournals = -3028,
    LIBZBS_EUmount = -3029,
    LIBZBS_ELoadJournalEntry = -3030,
    LIBZBS_EWriteSuperBlock = -3031,
    LIBZBS_EInvalidDeviceSize = -3032,
    LIBZBS_EJournal = -3033,
    LIBZBS_EPartition = -3034,
    LIBZBS_EMMap = -3035,
    LIBZBS_EMUnmap = -3036,
    LIBZBS_ENoJournal = -3037,
    LIBZBS_EUnknowCacheVersion = -3038,
    LIBZBS_EAlreadyInCheck = -3039,
    LIBZBS_EJournalBusy = -3040,
    LIBZBS_EPartitionWorkerBusy = -3041,
    LIBZBS_EBadExtentEpoch = -3042,
    LIBZBS_ENotFoundOrigin = -3043,
    LIBZBS_ENoAvailableDevID = -3044,
    LIBZBS_ELSMBusy = -3045,
    LIBZBS_EPromotion = -3046,
    LIBZBS_EWriteback = -3047,
    LIBZBS_EDeviceStatus = -3048,
    LIBZBS_EExtentEOF = -3049,
    LIBZBS_ELSMNotAllocData = -3050,
    LIBZBS_ENotReady = -5001,  // ==== libzbs
    LIBZBS_EStopped = -5002,
    LIBZBS_EBadHandle = -5003,
    LIBZBS_EIOError = -5004,
    LIBZBS_EDataChannelManager = -5005,
    LIBZBS_EIOThrottle = -5010,
    LIBZBS_ECancelled = -5011,
    LIBZBS_EResetVolume = -5012,
    LIBZBS_EAbortTask = -5013,
    LIBZBS_EDirtyBlockTrackError = -5014,
    LIBZBS_EInitiatorReservationConflict = -9001,  // ==== iscsi
    LIBZBS_EInitiatorInvalidURL = -9002,
    LIBZBS_EInitiatorConnectFail = -9003,
    LIBZBS_EInitiatorTimeOut = -9004,
    LIBZBS_EInitiatorLogoutFail = -9005,
    LIBZBS_EInitiatorDisconnectFail = -9006,
    LIBZBS_EInitiatorDiscoveryFail = -9007,
    LIBZBS_EInitiatorLoginFail = -9008,
    LIBZBS_EInitiatorPollError = -9009,
    LIBZBS_EInitiatorServiceError = -9010,
    LIBZBS_EInitiatorAlreadyLoggedIn = -9012,
    LIBZBS_EInitiatorReportLun = -9013,
    LIBZBS_EInitiatorUnmarshall = -9014,
    LIBZBS_EInitiatorResetLun = -9015,
    LIBZBS_EInitiatorWarmReset = -9016,
    LIBZBS_EInitiatorColdReset = -9017,
    LIBZBS_EInitiatorInquiry = -9018,
    LIBZBS_ERedirectorTargetProbe = -9050,  // ==== iscsi redirector
    LIBZBS_ERedirectorService = -9051,
    LIBZBS_ERedirectorConnection = -9052,
    LIBZBS_ESunRpc = -10001,  // ==== sunrpc
    LIBZBS_ERpcBind = -10002,
    LIBZBS_ECreateXprt = -10003,
    LIBZBS_EWrongRunner = -10101,  // ==== task
    LIBZBS_ERunnerInterrupt = -10102,
    LIBZBS_ETaskCanceled = -10103,
    LIBZBS_EInvalidOperation = -10104,
    LIBZBS_ETaskPaused = -10105,
    LIBZBS_ENetLink = -10201,  // ==== Network
    LIBZBS_EInterFace = -10202,
    LIBZBS_EBadAddress = -10203,
    LIBZBS_EARPBroadCastFailed = -10204,
    LIBZBS_ERDMACreateEventChannel = -10301,  // ====  RDMA
    LIBZBS_ERDMACreateID = -10302,
    LIBZBS_ERDMABind = -10303,
    LIBZBS_ERDMAListen = -10304,
    LIBZBS_ERDMAAccept = -10305,
    LIBZBS_ERDMAReject = -10306,
    LIBZBS_ERDMAConnect = -10307,
    LIBZBS_ERDMADisconnect = -10308,
    LIBZBS_ERDMACreateQP = -10309,
    LIBZBS_ERDMAEventMissingID = -10310,
    LIBZBS_ERDMAEventMissingVerbs = -10311,
    LIBZBS_ERDMARegisterMessages = -10320,
    LIBZBS_ERDMANotMemory = -10321,
    LIBZBS_ERDMAQueryDevice = -10330,
    LIBZBS_ERDMAPostRecv = -10331,
    LIBZBS_ERDMAPostSend = -10332,
    LIBZBS_ERDMAPostRead = -10333,
    LIBZBS_ERDMAPostWrite = -10334,
    LIBZBS_ERDMADeviceRemoved = -10335,
    LIBZBS_EInvalidReString = -10401,  // ==== regular expression
    LIBZBS_EReNotMatch = -10402,
    LIBZBS_EReInternalError = -10403,
    LIBZBS_ECompress = -10501,  // ==== compression
    LIBZBS_EDecompress = -10502,
    LIBZBS_ERecycleBinConfigError = -10901,  // ==== recycle bin
    LIBZBS_ETrashPoolError = -10902,
    LIBZBS_ERestoreTrashVolumeError = -10903,
    LIBZBS_ESweepTrashVolumeError = -10904,
    LIBZBS_ECheckTrashVolumeError = -10905,
} zbs_error_code_t;

extern uint32_t IOFlags_NO_STRIPE; /**< External variable representing the flag for no striping during IO operations. */

/**
 * @ingroup zbs_io_operation
 * @brief The callback called after the operation is done.
 *
 * This callback function will be invoked after the asynchronous operation is
 * completed.
 *
 * @param[in] rc The return code of the operation.
 * @param[in] data The data passed in by the client.
 */
typedef void (*zbs_cb_t)(int rc, void* data);

/**
 * @brief Change the params of logging module.
 *
 * @param[in] prog The name of the program.
 * @param[in] log_dir The dir of the logfile, no tail '/'.
 * @param[in] log_level The log level, see LIBZBS_LOG_INFO, LIBZBS_LOG_ERROR...
 * @param[in] max_log_size The approx. maximum log file size (in MB), the lib will create a new log when reach the size.
 */
void zbs_set_glog_params(const char* prog, const char* log_dir, int log_level, int max_log_size);

/**
 * @brief Turns off Google Logging (glog) for the specified program.
 *
 * @param[in] prog The name of the program.
 */
void zbs_set_glog_off(const char* prog);

/** @defgroup zbs_context_management ZBS Context Management
 *  @brief Functions related to ZBS context management
 */

/**
 * @ingroup zbs_context_management
 * @brief Retrieves the version information of the libzbs library.
 *
 * This function returns a `libzbs_version_t` structure that contains details
 * about the version of the libzbs library, including the major, minor, update,
 * and extra version numbers, as well as the full version string.
 *
 * @return A `libzbs_version_t` structure containing the version information of libzbs.
 */
libzbs_version_t zbs_get_version();

/**
 * @ingroup zbs_context_management
 * @brief Increase meta connection timeout to fit external access scene.
 *
 * @param[in] timeout_ms maximum meta connect timeout, a suggested value is 80ms.
 */
void zbs_enable_zadp_mode(int32_t timeout_ms);

/**
 * @brief Get the name of ZBS error code
 *
 * This function returns a string describing the ZBS error code.
 *
 * @param[in] errnum The negative integer returned as error code of zbs_* functions.
 *
 * @return A pointer to a null-terminated C string containing the name of the error code.
 * If the error code is unknown, NULL is returned.
 * The returned string is managed by zbs, it's not allowed to free the pointer outside.
 */
const char* zbs_strerror(int errnum);

/** @ingroup zbs_context_management
 * @brief Create internal ZBS context, for when the client is running inside ZBS cluster.
 *
 * @details  The resource will be released automatically when the thread exits.
 * @param[in] hosts ZBS hosts str, "zbs_ip:zk_port,zbs_ip:zk_port,...",
 * example: "127.0.0.1:2181,127.0.0.2:2181"
 * @param[out] error error string, the caller is responsible for freeing the memory.
 * @return zbs_t the created ZBS context if successful, nullptr if unsuccessful
 */
zbs_t zbs_create(const char* hosts, char** error);

/** @ingroup zbs_context_management
 * @brief Create external ZBS context, for when the client is running outside ZBS cluster.
 *
 * @param[in] hosts ZBS hosts str, "zbs_ip:data_port:meta_port,zbs_ip:data_port:meta_port,...",
 * example: "127.0.0.1:10201:10206"
 * @param[out] error error string,  the caller is responsible for freeing the memory.
 * @return zbs_t the created ZBS context if successful, nullptr if unsuccessful
 */
zbs_t zbs_create_external(const char* hosts, char** error);

/**
 * @ingroup zbs_context_management
 * @brief Create internal ZBS context with timeout, for when the client is running inside ZBS cluster.
 *
 * @param[in] hosts ZBS hosts str, "zbs_ip:zk_port,zbs_ip:zk_port,...",
 * example: "127.0.0.1:2181,127.0.0.2:2181"
 * @param[in] timeout_ms timeout of RPC calls and IO operations in ms, 0 means no timeout.
 *  the timeout of zbs_create() is 0, means never timeout, may cause IO hangs forever.
 * @param[out] error error string, the caller is responsible for freeing the memory.
 * @return zbs_t the created ZBS context if successful, nullptr if unsuccessful
 */
zbs_t zbs_create_with_timeout(const char* hosts, int timeout_ms, char** error);

/**
 * @ingroup zbs_context_management
 * @brief Create external ZBS context with timeout, for when the client is running outside ZBS cluster.
 *
 * @param[in] hosts ZBS hosts str, "zbs_ip:data_port:meta_port,zbs_ip:data_port:meta_port,...",
 * example: "127.0.0.1:10201:10206"
 * @param[in] timeout_ms timeout of RPC calls in ms
 * @param[out] error error string, the caller is responsible for freeing the memory.
 * @return zbs_t the created ZBS context if successful, nullptr if unsuccessful
 */
zbs_t zbs_create_external_with_timeout(const char* hosts, int timeout_ms, char** error);

/**
 * @ingroup zbs_context_management
 * @brief Release the ZBS context resource, the caller is responsible for freeing the ZBS context
 *
 * @param[in] zbs The ZBS Context to destroy.
 */
void zbs_destroy(zbs_t zbs);

/**
 * @ingroup zbs_io_operation
 * @brief Run function async in ZBS thread
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] routine the function to be called asynchronously.
 * @param[in] data The data passed in by the client.
 */
void zbs_run_async(zbs_t zbs, zbs_cb_t routine, void* data);

/**
 * @brief Get the error of the last synchronized operation.
 *
 * Note: only last sync API's error could be got in this way.
 *
 * @param[in] zbs The ZBS Context.
 * @param[out] error Pointer to a char pointer where the error message will be stored.
 * caller is responsible for freeing the memory, see zbs_free_err_str(char *error).
 */
void zbs_err_str(zbs_t zbs, char** error);

/**
 * @brief Free the error string.
 *
 * This function is usually called by clients written in other languages, such as Python.
 *
 * @param[in] error The error string to be freed.
 */
void zbs_free_err_str(char* error);

/**
 * @defgroup zbs_pool_management Pool Management
 * @brief Functions related to pool management.
 *
 */

/**
 * @ingroup zbs_pool_management
 * @brief Create a new storage pool.
 *
 * This function creates a new storage pool with the specified name and storage pool ID.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] name The name of the storage pool.
 * @param[out] pool Pointer to a zbs_pool_t variable where the created pool will be stored.
 * @param[in] storage_pool_id The ID of the storage pool. [optional]
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_pool_create(zbs_t zbs, const char* name, zbs_pool_t* pool, const char* storage_pool_id);

/**
 * @ingroup zbs_pool_management
 * @brief Get a storage pool by its URI (Deprecated).
 *
 * This function retrieves a storage pool based on its URI.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] uri The URI of the storage pool.
 * @param[out] pool Pointer to a zbs_pool_t variable where the retrieved pool will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_pool_get_by_uri(zbs_t zbs, const char* uri, zbs_pool_t* pool);

/**
 * @ingroup zbs_pool_management
 * @brief Get a storage pool by its ID.
 *
 * This function retrieves a storage pool based on its ID.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] id The ID of the storage pool.
 * @param[out] pool Pointer to a zbs_pool_t variable where the retrieved pool will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_pool_get_by_id(zbs_t zbs, const char* id, zbs_pool_t* pool);

/**
 * @ingroup zbs_pool_management
 * @brief Get a storage pool by its name.
 *
 * This function retrieves a storage pool based on its name.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] name The name of the storage pool.
 * @param[out] pool Pointer to a zbs_pool_t variable where the retrieved pool will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_pool_get_by_name(zbs_t zbs, const char* name, zbs_pool_t* pool);

/**
 * @ingroup zbs_pool_management
 * @brief Delete a storage pool.
 *
 * This function deletes the storage pool with the specified name.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] name The name of the storage pool to delete.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_pool_delete(zbs_t zbs, const char* name);

/**
 * @ingroup zbs_pool_management
 * @brief List all storage pools.
 *
 * This function retrieves a list of all storage pools.
 *
 * @param[in] zbs The ZBS Context.
 * @param[out] pools Pointer to a zbs_pool_t pointer where the list of pools will be stored.
 * The caller is responsible for freeing the allocated memory.
 * @return 0 for success, negative number denoting the error code, positive number for count of returned objs.
 */
int zbs_pool_list(zbs_t zbs, zbs_pool_t** pools);

// ==== volume's sync API

/**
 * @defgroup zbs_volume_management Volume Management
 * @brief Functions related to volume management.
 *
 * These functions provide operations for managing volumes within a storage system.
 */

/**
 * @ingroup zbs_volume_management
 * @brief Create a new volume by URI.
 *
 * This function creates a new volume with the specified URI, size, replica number, and thin provision flag.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] path The URI of the volume.
 * @param[in] size The size of the volume.
 * @param[in] replica_num The number of replicas for the volume.
 * @param[in] thin_provision The thin provision flag for the volume.
 * @param[out] volume Pointer to a zbs_volume_t variable where the created volume will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_volume_create_by_uri(zbs_t zbs, const char* path, uint64_t size, uint32_t replica_num, bool thin_provision,
                             zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Create a new volume by pool and volume name.
 *
 * This function creates a new volume within the specified pool and with the specified volume name,
 * size, replica number, and thin provision flag.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] pool_name The name of the pool where the volume will be created.
 * @param[in] volume_name The name of the volume.
 * @param[in] size The size of the volume.
 * @param[in] replica_num The number of replicas for the volume.
 * @param[in] thin_provision The thin provision flag for the volume.
 * @param[out] volume Pointer to a zbs_volume_t variable where the created volume will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_volume_create(zbs_t zbs, const char* pool_name, const char* volume_name, uint64_t size, uint32_t replica_num,
                      int thin_provision, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Get a volume by its URI.
 *
 * This function retrieves a volume based on its URI.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] uri The URI of the volume.
 * @param[out] volume Pointer to a zbs_volume_t variable where the retrieved volume will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_volume_get_by_uri(zbs_t zbs, const char* uri, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Get a volume by its ID.
 *
 * This function retrieves a volume based on its ID.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume.
 * @param[out] volume Pointer to a zbs_volume_t variable where the retrieved volume will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_volume_get_by_id(zbs_t zbs, const char* volume_id, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Get a volume by its pool name and volume name.
 *
 * This function retrieves a volume based on its pool name and volume name.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] pool_name The name of the pool where the volume resides.
 * @param[in] volume_name The name of the volume.
 * @param[out] volume Pointer to a zbs_volume_t variable where the retrieved volume will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_volume_get_by_name(zbs_t zbs, const char* pool_name, const char* volume_name, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Get a volume by its file path.
 *
 * This function retrieves a volume based on its file path.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] path The file path of the volume.
 * @param[out] volume Pointer to a zbs_volume_t variable where the retrieved volume will be stored.
 * @return int Returns 0 on success, or an error code on failure.
 */
int zbs_volume_get_by_file_path(zbs_t zbs, const char* path, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Retrieves a volume based on its LUN ID and target name.
 *
 * This function retrieves a volume based on its LUN ID and target name.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] lun_id The LUN ID of the volume.
 * @param[in] target_name The name of the target.
 * @param[out] volume Pointer to a zbs_volume_t variable to store the retrieved volume.
 * @return 0 on success, or an error code on failure.
 */
int zbs_volume_get_by_lun_id(zbs_t zbs, uint32_t lun_id, const char* target_name, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Retrieves a volume based on its LUN name and target name.
 *
 * This function retrieves a volume based on its LUN name and target name.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] lun_name The name of the LUN.
 * @param[in] target_name The name of the target.
 * @param[out] volume Pointer to a zbs_volume_t variable to store the retrieved volume.
 * @return 0 on success, or an error code on failure.
 */
int zbs_volume_get_by_lun_name(zbs_t zbs, const char* lun_name, const char* target_name, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Retrieves a volume based on its namespace ID and subsystem name.
 *
 * This function retrieves a volume based on its namespace ID and subsystem name.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] ns_id The ID of the namespace.
 * @param[in] subsys_name The name of the subsystem.
 * @param[out] volume Pointer to a zbs_volume_t variable to store the retrieved volume.
 * @return 0 on success, or an error code on failure.
 */
int zbs_volume_get_by_ns_id(zbs_t zbs, uint32_t ns_id, const char* subsys_name, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Retrieves a volume based on its namespace name and subsystem name.
 *
 * This function retrieves a volume based on its namespace name and subsystem name.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] ns_name The name of the namespace.
 * @param[in] subsys_name The name of the subsystem.
 * @param[out] volume Pointer to a zbs_volume_t variable to store the retrieved volume.
 * @return 0 on success, or an error code on failure.
 */
int zbs_volume_get_by_ns_name(zbs_t zbs, const char* ns_name, const char* subsys_name, zbs_volume_t* volume);

/**
 * @ingroup zbs_volume_management
 * @brief Deletes a volume based on its pool name and volume name.
 *
 * This function deletes a volume based on its pool name and volume name.
 * If the volume is associated with a LUN/File/NS, deleting the LUN/File/NS
 * will also remove the corresponding volume, deleting the volume directly will get an error.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] pool_name The name of the pool where the volume resides.
 * @param[in] volume_name The name of the volume to be deleted.
 * @param[in] delete_permanently The flag of the volume to be deleted permanently, only works if recycle_bin is enabled.
 * The default is false.
 * @return 0 on success, or an error code on failure.
 */
int zbs_volume_delete_by_name(zbs_t zbs, const char* pool_name, const char* volume_name);
int zbs_volume_delete_by_name_v2(zbs_t zbs, const char* pool_name, const char* volume_name, bool delete_permanently);

/**
 * @ingroup zbs_volume_management
 * @brief Deletes a volume based on its ID.
 *
 * This function deletes a volume based on its ID.
 * If the volume is associated with a LUN/File/NS, deleting the LUN/File/NS
 * will also remove the corresponding volume, deleting the volume directly will get an error.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] volume_id The ID of the volume to be deleted.
 * @param[in] delete_permanently The flag of the volume to be deleted permanently, only works if recycle_bin is enabled.
 * The default is false.
 * @return 0 on success, or an error code on failure.
 */
int zbs_volume_delete(zbs_t zbs, const char* volume_id);
int zbs_volume_delete_v2(zbs_t zbs, const char* volume_id, bool delete_permanently);

/**
 * @ingroup zbs_volume_management
 * @brief Retrieves a list of volumes within a specific pool.
 *
 * This function retrieves a list of volumes within a specific pool.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] pool_id The ID of the pool from which the volumes will be listed.
 * @param[out] volumes Pointer to a zbs_volume_t array to store the retrieved volumes.
 * The caller is responsible for freeing the allocated memory.
 * @return 0 for success, negative number denoting the error code, positive number for count of returned objs.
 */
int zbs_volume_list(zbs_t zbs, const char* pool_id, zbs_volume_t** volumes);

/**
 * @ingroup zbs_volume_management
 * @brief Clones a volume based on its ID.
 *
 * This function clones a volume based on its ID.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] volume_id The ID of the volume to be cloned.
 * @param[in] dst_pool_name The name of the destination pool for the cloned volume.
 * @param[in] dst_volume_name The name of the cloned volume.
 * @return 0 on success, or an error code on failure.
 */
int zbs_volume_clone_by_id(zbs_t zbs, const char* volume_id, const char* dst_pool_name, const char* dst_volume_name);

/**
 * @ingroup zbs_volume_management
 * @brief  Resize the volume to the specified size in bytes.
 * If the volume is associated with a LUN/File/NS, LUN/File/NS will be resized.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] volume_id The ID of the volume to be truncated.
 * @param[in] size The new size of the volume, resize to a smaller size is not allowed.
 * @return 0 on success, or an error code on failure.
 */
int zbs_volume_truncate(zbs_t zbs, const char* volume_id, uint64_t size);

// ==== Snapshot

/**
 * @defgroup zbs_snapshot_management Snapshot Management
 * @brief Functions for managing snapshots.
 */

/**
 * @ingroup zbs_snapshot_management
 * @brief Creates a snapshot of a volume based on its ID.
 *
 * This function creates a snapshot of a volume based on its ID.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to create a snapshot of.
 * @param[in] snapshot_name The name of the snapshot.
 * @param[in] snapshot_desc The description of the snapshot.
 * @param[out] zbs_snapshot Pointer to a zbs_snapshot_t variable to store the created snapshot.
 * @return 0 on success, or an error code on failure.
 */
int zbs_snapshot_create_by_volume_id(zbs_t zbs, const char* volume_id, const char* snapshot_name,
                                     const char* snapshot_desc, zbs_snapshot_t* zbs_snapshot);

/**
 * @ingroup zbs_snapshot_management
 * @brief Deletes a snapshot based on its ID.
 *
 * This function deletes a snapshot based on its ID.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] snapshot_id The ID of the snapshot to be deleted.
 * @param[in] delete_permanently The flag of the volume to be deleted permanently, only works if recycle_bin is enabled.
 * The default is false.
 * @return 0 on success, or an error code on failure.
 */
int zbs_snapshot_delete_by_id(zbs_t zbs, const char* snapshot_id);
int zbs_snapshot_delete_by_id_v2(zbs_t zbs, const char* snapshot_id, bool delete_permanently);

/**
 * @ingroup zbs_snapshot_management
 * @brief Retrieves a list of snapshots within a specific pool.
 *
 * This function retrieves a list of snapshots within a specific pool.
 * Includes:
 *     - snapshots associated with volume in the pool
 *     - snapshots not associate with any volume in the pool, but in the pool.
 * @param[in] zbs The ZBS Context
 * @param[in] pool_name The name of the pool from which the snapshots will be listed.
 * @param[out] snapshots Pointer to a zbs_snapshot_t array to store the retrieved snapshots.
 * The caller is responsible for freeing the allocated memory.
 * @return 0 on success, or an error code on failure.
 */
int zbs_snapshot_list_by_pool_name(zbs_t zbs, const char* pool_name, zbs_snapshot_t** snapshots);

/**
 * @ingroup zbs_snapshot_management
 * @brief Retrieves a list of snapshots associatedd with a specific volume.
 *
 * This function retrieves a list of snapshots associatedd with a specific volume.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume from which the snapshots will be listed.
 * @param[out] snapshots Pointer to a zbs_snapshot_t array to store the retrieved snapshots.
 * The caller is responsible for freeing the allocated memory.
 * @return 0 on success, or an error code on failure.
 */
int zbs_snapshot_list_by_volume_id(zbs_t zbs, const char* volume_id, zbs_snapshot_t** snapshots);

/**
 * @ingroup zbs_snapshot_management
 * @brief Retrieves a snapshot by its ID.
 *
 * This function retrieves a snapshot by its ID.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] snapshot_id The ID of the snapshot to retrieve.
 * @param[out] snapshot Pointer to a zbs_snapshot_t structure to store the retrieved snapshot.
 * @return 0 on success, or an error code on failure.
 */
int zbs_snapshot_get_by_id(zbs_t zbs, const char* snapshot_id, zbs_snapshot_t* snapshot);

/**
 * @ingroup zbs_snapshot_management
 * @brief Retrieves the PExtent of a volume based on its ID.
 *
 * This function retrieves the PExtent of a volume based on its ID.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume/snapshot.
 * @param[out] pextents Pointer to a zbs_pextent_t array to store the retrieved PExtents.
 * The caller is responsible for freeing the allocated memory.
 * @return 0 on success, less than 0 is an error code on failure.
 */
int zbs_pextents_get_by_volume_id(zbs_t zbs, const char* volume_id, zbs_pextent_t** pextents);

/**
 * @ingroup zbs_snapshot_management
 * @brief Rolls back a volume to a specific snapshot.
 *
 * This function rolls back a volume to a specific snapshot.
 * It is possible to roll back a snapshot to a volume that is not its source.
 * The effect is the data from the snapshot is used to overwrite the volume.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to be rolled back.
 * @param[in] snapshot_id The ID of the snapshot to roll back to.
 * @return 0 on success, or an error code on failure.
 */
int zbs_rollback_snapshot(zbs_t zbs, const char* volume_id, const char* snapshot_id);

// ==== I/O API
/**
 * @defgroup zbs_io_operation I/O Operations
 * @brief Functions for performing I/O operations.
 *
 * We provide two types of APIs for I/O read/write. Clients, such as QEMU, can use
 * asynchronous functions for reading and writing. Other clients can use synchronous
 * functions.
 */

/**
 * @ingroup zbs_io_operation
 * @brief Read data from a volume.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to read from.
 * @param[out] buf Pointer to a buffer to store the read data.
 * @param[in] len The length of the data to read, maximum to 2MiB(2097152).
 * @param[in] offset The offset within the volume to start reading from.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_read(zbs_t zbs, const char* volume_id, char* buf, uint32_t len, uint64_t offset);

/**
 * @ingroup zbs_io_operation
 * @brief Read data from a volume with flags.
 *
 * This function reads data from a volume with optional flags.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to read from.
 * @param[out] buf Pointer to a buffer to store the read data.
 * @param[in] len The length of the data to read, maximum to 2MiB(2097152).
 * @param[in] offset The offset within the volume to start reading from.
 * @param[in] flags The optional flags for the read operation. Can be 0 or IOFlags_NO_STRIPE.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_read_ex(zbs_t zbs, const char* volume_id, char* buf, uint32_t len, uint64_t offset, uint32_t flags);

/**
 * @ingroup zbs_io_operation
 * @brief Write data to a volume.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to write to.
 * @param[in] buf Pointer to the data to write.
 * @param[in] len The length of the data to write, maximum to 2MiB(2097152).
 * @param[in] offset The offset within the volume to start writing to.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_write(zbs_t zbs, const char* volume_id, char* buf, uint32_t len, uint64_t offset);

/**
 * @ingroup zbs_io_operation
 * @brief Write data to a volume with flags.
 *
 * This function writes data to a volume with optional flags.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to write to.
 * @param[in] buf Pointer to the data to write.
 * @param[in] len The length of the data to write, maximum to 2MiB(2097152).
 * @param[in] offset The offset within the volume to start writing to.
 * @param[in] flags The optional flags for the write operation. Can be 0 or IOFlags_NO_STRIPE.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_write_ex(zbs_t zbs, const char* volume_id, char* buf, uint32_t len, uint64_t offset, uint32_t flags);

/**
 * @ingroup zbs_io_operation
 * @brief Read data from a volume asynchronously.
 *
 * This function reads data from a volume asynchronously. It invokes the specified callback function
 * when the read operation is completed or when invoking the next libzbs API calls or zbs_poll.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to read from.
 * @param[out] buf Pointer to a buffer to store the read data.
 * @param[in] len The length of the data to read, maximum to 2MiB(2097152).
 * @param[in] offset The offset within the volume to start reading from.
 * @param[in] cb The callback function to be called when the read operation is completed, is called in a separate
 * thread, manage the shared resource carefully.
 * @param[in] data A user-defined data to be passed to the callback function.
 */
void zbs_read_async(zbs_t zbs, const char* volume_id, char* buf, uint32_t len, uint64_t offset, zbs_cb_t cb,
                    void* data);

/**
 * @ingroup zbs_io_operation
 * @brief Read data from a volume asynchronously with flags.
 *
 * This function reads data from a volume asynchronously with optional flags.
 * It invokes the specified callback function when the read operation is completed
 * or when invoking the next libzbs API calls or zbs_poll.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to read from.
 * @param[out] buf Pointer to a buffer to store the read data.
 * @param[in] len The length of the data to read, maximum to 2MiB(2097152).
 * @param[in] offset The offset within the volume to start reading from.
 * @param[in] cb The callback function to be called when the read operation is completed, is called in a separate
 * thread, manage the shared resource carefully.
 * @param[in] data A user-defined data to be passed to the callback function.
 * @param[in] flags The optional flags for the read operation. Can be 0 or IOFlags_NO_STRIPE.
 */
void zbs_read_async_ex(zbs_t zbs, const char* volume_id, char* buf, uint32_t len, uint64_t offset, zbs_cb_t cb,
                       void* data, uint32_t flags);

/**
 * @ingroup zbs_io_operation
 * @brief Write data to a volume asynchronously.
 *
 * This function writes data to a volume asynchronously. It invokes the specified callback function
 * when the write operation is completed.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to write to.
 * @param[in] buf Pointer to the data to write.
 * @param[in] len The length of the data to write, maximum to 2MiB(2097152).
 * @param[in] offset The offset within the volume to start writing to.
 * @param[in] cb The callback function to be called when the write operation is completed, is called in a separate
 * thread, manage the shared resource carefully.
 * @param[in] data A user-defined data to be passed to the callback function.
 */
void zbs_write_async(zbs_t zbs, const char* volume_id, char* buf, uint32_t len, uint64_t offset, zbs_cb_t cb,
                     void* data);

/**
 * @ingroup zbs_io_operation
 * @brief Write data to a volume asynchronously with flags.
 *
 * This function writes data to a volume asynchronously with optional flags.
 * It invokes the specified callback function when the write operation is completed
 * or when invoking the next libzbs API calls or zbs_poll.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The ID of the volume to write to.
 * @param[in] buf Pointer to the data to write.
 * @param[in] len The length of the data to write, maximum to 2MiB(2097152).
 * @param[in] offset The offset within the volume to start writing to.
 * @param[in] cb The callback function to be called when the write operation is completed, is called in a separate
 * thread, manage the shared resource carefully.
 * @param[in] data A user-defined data to be passed to the callback function.
 * @param[in] flags The optional flags for the write operation. Can be 0 or IOFlags_NO_STRIPE.
 */
void zbs_write_async_ex(zbs_t zbs, const char* volume_id, char* buf, uint32_t len, uint64_t offset, zbs_cb_t cb,
                        void* data, uint32_t flags);

/**
 * @brief Get the summary of the cluster.
 *
 * @param[in] zbs The ZBS Context
 * @param[out] summary Pointer to a zbs_cluster_summary_t structure to store the cluster summary.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_get_cluster_summary(zbs_t zbs, zbs_cluster_summary_t* summary);

/**
 * @ingroup zbs_io_operation
 * @brief Polls the ZBS async I/O queue.
 *
 * This function polls the ZBS async I/O queue, checking for completed I/O operations.
 * It is useful for handling asynchronous I/O operations.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] timeout The timeout value in milliseconds. Use 0 for non-blocking mode or a negative value for an
 * indefinite timeout.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_poll(zbs_t zbs, int timeout);

/**
 * @defgroup zbs_lun_management iSCSI LUN Management
 * @brief Functions related to managing LUNs.
 */

/**
 * @ingroup zbs_lun_management
 * @brief Add allowed initiators for a LUN.
 *
 * This function adds the specified initiators to the list of allowed initiators for a LUN.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target_name The name of the target.
 * @param[in] lun_id The ID of the LUN.
 * @param[in] new_initiators The initiators to be added, separated by ','.
 * Example: "iqn.2016-04.com.open-iscsi:123abc,iqn.2016-04.com.open-iscsi:123abc",
 * "\*\/\*"(\ is escape sign) means all allowed, ""(empty string) means all banned.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_lun_add_allowed_initiators(zbs_t zbs, const char* target_name, uint32_t lun_id, const char* new_initiators);

/**
 * @ingroup zbs_lun_management
 * @brief Remove allowed initiators from a LUN.
 *
 * This function removes the specified initiators from the list of allowed initiators for a LUN.
 *
 * @param[in] zbs The ZBS Context.
 * @param[in] target_name The name of the target.
 * @param[in] lun_id The ID of the LUN.
 * @param[in] initiators The initiators to be removed, separated by a ','.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_lun_remove_allowed_initiators(zbs_t zbs, const char* target_name, uint32_t lun_id, const char* initiators);

/**
 * @ingroup zbs_lun_management
 * @brief Set single access mode for a LUN.
 *
 * This function enables or disables single access mode for a LUN.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target_name The name of the target.
 * @param[in] lun_id The ID of the LUN.
 * @param[in] enable Set to true to enable single access mode, or false to disable it.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_lun_set_single_access(zbs_t zbs, const char* target_name, uint32_t lun_id, bool enable);

/**
 * @ingroup zbs_lun_management
 * @brief Update allowed initiators for a LUN.
 *
 * This function updates the list of allowed initiators for a LUN with the specified initiators.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target The name of the target.
 * @param[in] lun_id The ID of the LUN.
 * @param[in] new_initiators The new initiators to be set, separated by a ','.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_lun_update_allowed_initiators(zbs_t zbs, const char* target, uint32_t lun_id, const char* new_initiators);

/**
 * @defgroup zbs_target_management iSCSI Target Management
 * @brief Functions related to managing Targets.
 */

/**
 * @brief Create a target.
 * @ingroup zbs_target_management
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target_name The target name, only [a-zA-Z0-9-.] is allowed
 * @param[out] target The returned target.
 * @return Returns 0 on success, or an error code on failure.
 */
int zbs_target_create(zbs_t zbs, const char* target_name, zbs_target_t* target);

/**
 * @brief Delete a target by target name.
 * @ingroup zbs_target_management
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target_name The target name, only [a-zA-Z0-9-.] is allowed
 * @return Returns 0 on success, or an error code on failure.
 */
int zbs_target_delete_by_name(zbs_t zbs, const char* target_name);

/**
 * @brief  Get a target by target name.
 * @ingroup zbs_target_management
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target_name The target name, only [a-zA-Z0-9-.] is allowed
 * @param[out] target The returned target.
 * @return Returns 0 on success, or an error code on failure.
 */
int zbs_target_get_by_name(zbs_t zbs, const char* target_name, zbs_target_t* target);

/**
 * @brief  Get a target by target ID.
 * @ingroup zbs_target_management
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target_id The target ID.
 * @param[out] target The returned target.
 * @return Returns 0 on success, or an error code on failure.
 */
int zbs_target_get_by_id(zbs_t zbs, const char* target_id, zbs_target_t* target);

/**
 * @brief Create a LUN.
 * @ingroup zbs_lun_management
 *
 * @param[in] zbs The ZBS Context
 * @param[in] lun_name The LUN name, only [a-zA-Z0-9-.] is allowed.
 * @param[in] target_name The target name associated with the LUN.
 * @param[in] size The size of the LUN.
 * @param[out] lun The returned LUN.
 * @return Returns 0 on success, or an error code on failure.
 */
int zbs_lun_create(zbs_t zbs, const char* lun_name, const char* target_name, uint64_t size, zbs_lun_t* lun);

/**
 * @ingroup zbs_lun_management
 * @brief Delete a LUN.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] lun_id The LUN ID.
 * @param[in] target The target name associated with the LUN.
 * @param[in] delete_permanently The flag of the volume to be deleted permanently, only works if recycle_bin is enabled.
 * The default is false.
 * @return Returns 0 on success, or an error code on failure.
 */
int zbs_lun_delete(zbs_t zbs, uint32_t lun_id, const char* target);
int zbs_lun_delete_v2(zbs_t zbs, uint32_t lun_id, const char* target, bool delete_permanently);

/**
 * @ingroup zbs_lun_management
 * @brief Get information about a LUN.
 *
 * This function retrieves information about a specific LUN.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target The name of the target.
 * @param[in] lun_id The ID of the LUN.
 * @param[out] lun Pointer to a zbs_lun_t structure to store the retrieved LUN information.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_lun_get(zbs_t zbs, const char* target, uint32_t lun_id, zbs_lun_t* lun);

/**
 * @ingroup zbs_lun_management
 * @brief Retrieve the list of LUNs associated with a specific target in the ZBS context.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] target_name The name of the target.
 * @param[out] luns A pointer to the variable that will hold the list of zbs_lun_t structures representing the LUNs.
 *             This pointer should be initialized to nullptr before calling the function.
 *             The function will allocate memory for the list of LUNs and update the pointer.
 *             The caller is responsible for freeing the allocated memory.
 *             call zbs_lun_free_allowed_initiators_memory() before free a zbs_lun_t*.
 * @return 0 for success, negative number denoting the error code, positive number for count of returned objs.
 */
int zbs_lun_list(zbs_t zbs, const char* target_name, zbs_lun_t** luns);

/**
 * @ingroup zbs_lun_management
 * @brief Free memory allocated for allowed initiators in a LUN structure.
 *
 * This function frees the memory allocated for the allowed initiators in a zbs_lun_t structure.
 *
 * @param[in] lun Pointer to the zbs_lun_t structure to free the allowed initiators memory.
 * @return 0 on success, or a negative number denoting the error code.
 */
int zbs_lun_free_allowed_initiators_memory(zbs_lun_t* lun);

/**
 * @defgroup zbs_volume_compare Volume Comparison
 * @brief Functions related to comparing volumes and retrieving differences.
 */

typedef void* zbs_diff_t;
typedef void* zbs_diff_iter_t;

/**
 * @brief Structure representing a range.
 * @ingroup zbs_structs
 */
struct range_uint64_t {
    uint64_t start;  /**< The starting offset of the range */
    uint64_t length; /**< The length of the range */
};

typedef struct range_uint64_t diff_range_t;

/**
 * @ingroup zbs_volume_compare
 * @brief Compare two volumes and retrieve the difference between them.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id_1 The UUID of the base volume or snapshot to compare with.
 * @param[in] volume_id_2 The UUID of the volume or snapshot to compare.
 * @param[in] start_gb The starting point of the comparison (in GB).
 * @param[in] length_gb The length of the comparison (in GB). Can be zero to compare the remainder of volumes.
 * @param[out] result The generated volume difference, which needs to be released by zbs_destroy_diff.
 * @return 0 on success, a negative number denotes an error code.
 */
int zbs_get_volume_diff(zbs_t zbs, const char* volume_id_1, const char* volume_id_2, uint32_t start_gb,
                        uint32_t length_gb, zbs_diff_t* result);

/**
 * @ingroup zbs_volume_compare
 * @brief Get the written area of a volume.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] volume_id The UUID of the volume or snapshot to get written area.
 * @param[in] start_gb The starting point of the comparison (in GB).
 * @param[in] length_gb The length of the comparison (in GB). Can be zero to compare the remainder of the volume.
 * @param[out] result The generated volume difference, which needs to be released by zbs_destroy_diff.
 * @return 0 on success, a negative number denotes an error code.
 */
int zbs_get_written_area(zbs_t zbs, const char* volume_id, uint32_t start_gb, uint32_t length_gb, zbs_diff_t* result);

/**
 * @ingroup zbs_volume_compare
 * @brief Get the return code of a volume difference.
 *
 * @param[in] diff The volume difference.
 * @return The return code of the volume difference.
 */
int zbs_diff_get_rc(zbs_diff_t diff);

/**
 * @ingroup zbs_volume_compare
 * @brief Destroy a volume difference and release associated resources.
 *
 * @param[in] diff The volume difference to destroy.
 */
void zbs_destroy_diff(zbs_diff_t diff);

/**
 * @ingroup zbs_volume_compare
 * @brief Dereference a volume difference iterator and retrieve the diff range.
 *
 * @param[in] iterator The volume difference iterator.
 * @return The diff range at the current iterator position.
 */
diff_range_t zbs_diff_iter_deref(zbs_diff_iter_t iterator);

/**
 * @ingroup zbs_volume_compare
 * @brief Get the iterator pointing to the beginning of a volume difference.
 *
 * @param[in] diff The volume difference.
 * @param[in] block_size The expected size of each block in the volume difference.
 * @return The iterator pointing to the beginning of the volume difference.
 */
zbs_diff_iter_t zbs_diff_iter_begin(zbs_diff_t diff, uint64_t block_size);

/**
 * @ingroup zbs_volume_compare
 * @brief Get the iterator pointing to the next position in a volume difference.
 *
 * @param[in] iterator The current iterator position.
 * @return The iterator pointing to the next position in the volume difference.
 */
zbs_diff_iter_t zbs_diff_iter_next(zbs_diff_iter_t iterator);

/**
 * @ingroup zbs_volume_compare
 * @brief Get the iterator pointing to the end of a volume difference.
 *
 * @param[in] diff The volume difference.
 * @return The iterator pointing to the end of the volume difference.
 */
zbs_diff_iter_t zbs_diff_iter_end(zbs_diff_t diff);

/**
 * @ingroup zbs_volume_compare
 * @brief Range producer function.
 *
 * @param[in] data Pointer to the user defined structure, setup in zbs_range_automata_config::producer_data.
 * @param[out] range_buffer Pointer to the range_uint64_t structure to store the produced range.
 * @return True if all data has been produced, otherwise false.
 */
typedef bool (*zbs_range_producer_t)(void* data, struct range_uint64_t* range_buffer);

/**
 * @ingroup zbs_structs
 * @brief Range consumer function.
 *
 * @param[in] data Pointer to the user defined structure, setup in zbs_range_automata_config::producer_data.
 * @param[in] range The range to be consumed.
 * @return 0 on success, a negative number denotes an error code.
 */
typedef int (*zbs_range_consumer_t)(void* data, struct range_uint64_t range);

/**
 * @ingroup zbs_volume_compare
 * @brief Configuration structure for the range automata.
 */
struct zbs_range_automata_config {
    zbs_range_producer_t producer_f; /**< A pointer to the producer function that generates range data. */
    void* producer_data;             /**< A pointer to the data used by the producer function. */

    zbs_range_consumer_t consumer_f; /**< A pointer to the consumer function that processes range data. */
    void** consumer_datas;           /**< An array of pointers to the data used by the consumer functions. */
    uint32_t consumer_count;         /**< The number of consumers in the range automata. */
};

/**
 * @ingroup zbs_volume_compare
 * @brief Run the range automata using a specified configuration.
 *
 * This is a producer-consumer framework to process the data specified by volume ranges.
 *
 * @param[in] zbs The ZBS Context
 * @param[in] range_config The configuration for the range automata.
 * @return 0 on success, a negative number denotes an error code.
 */
int zbs_run_range_automata(zbs_t zbs, struct zbs_range_automata_config* range_config);

#ifdef __cplusplus
}
#endif

#ifdef LIBZBS_BUILDING
#pragma GCC visibility pop
#endif

#endif /* SRC_INCLUDE_ZBS_LIBZBS_H_ */
