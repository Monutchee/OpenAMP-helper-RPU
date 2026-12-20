#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define RPMSG_NO_IPI
#define POLL_BASE_ADDR 0
#define IPI_IRQ_VECT_ID 0
#define IPI_CHN_BITMASK 0
#define SHARED_MEM_PA 0
#define SHARED_MEM_SIZE 4096
#define SHARED_BUF_OFFSET 0
#define DEVICE_NONSHARED 0
#define PRIV_RW_USER_RW 0
#define NORM_NSHARED_NCACHE 0
#define RSC_NOTIFY_ID_ANY 0
#define VIRTIO_CONFIG_STATUS_DRIVER_OK 4
#define ML_INFO(...) ((void)0)
#define ML_ERR(...) ((void)0)
#define pdMS_TO_TICKS(ms) (ms)
#define metal_container_of(p, type, member) ((type *)((char *)(p) - offsetof(type, member)))

typedef uintptr_t metal_phys_addr_t;
typedef unsigned TickType_t;
struct metal_io_region {
    void *virt;
    metal_phys_addr_t *physmap;
    size_t size, page_shift, page_mask, mem_flags;
    void *ops[1];
};
struct metal_device {
    const char *name;
    void *bus;
    unsigned num_regions;
    struct metal_io_region regions[1];
    void *node[1];
};
struct remoteproc { void *priv; struct metal_io_region *rsc_io; };
struct virtio_device { int unused; };
struct rpmsg_device { int unused; };
struct rpmsg_virtio_device { struct virtio_device *vdev; struct rpmsg_device rdev; };
struct rpmsg_virtio_shm_pool { int unused; };
typedef void (*rpmsg_ns_bind_cb)(struct rpmsg_device *, const char *, uint32_t);

#include "platform_info.h"

/* The linker discards unrelated platform setup and polling functions. */
struct fw_rsc_vdev { int unused; };
struct fw_rsc_vdev_vring { int unused; };
struct fw_rsc_trace { int unused; };
void vTaskDelay(TickType_t);
void xil_printf(const char *, ...);
int metal_register_generic_device(struct metal_device *);
struct remoteproc_ops;
struct remoteproc *remoteproc_init(struct remoteproc *, const struct remoteproc_ops *, void *);
void *remoteproc_mmap(struct remoteproc *, metal_phys_addr_t *, void *, size_t,
                      unsigned, struct metal_io_region **);
int remoteproc_set_rsc_table(struct remoteproc *, void *, size_t);
void remoteproc_remove(struct remoteproc *);
int virtio_get_status(struct virtio_device *, uint8_t *);
uint32_t metal_io_read32(struct metal_io_region *, unsigned);
int remoteproc_get_notification(struct remoteproc *, uint32_t);
