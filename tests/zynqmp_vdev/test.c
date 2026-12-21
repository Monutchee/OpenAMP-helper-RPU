#include <assert.h>
#include "stubs.h"

static struct remoteproc proc;
static struct metal_io_region io;
static struct virtio_device virtio;
static struct rpmsg_virtio_device *live;
static enum failure_point { SUCCESS, NO_MEMORY, NO_IO, NO_VIRTIO, INIT_FAILED } failure;
static const char *expected;

static void *metal_allocate_memory(size_t size)
{
    assert(*expected++ == 'A' && !live && size == sizeof(*live));
    if (failure == NO_MEMORY)
        return NULL;
    live = malloc(size);
    assert(live);
    return live;
}

static void metal_free_memory(void *ptr)
{
    assert(*expected++ == 'F' && ptr && ptr == live);
    free(ptr);
    live = NULL;
}

#define remoteproc_get_io_with_pa(proc, pa) (failure == NO_IO ? NULL : &io)
#define metal_io_phys_to_virt(io, pa) ((io)->virt)
#define rpmsg_virtio_init_shm_pool(pool, buffer, size) ((void)(buffer))
#define rpmsg_virtio_get_rpmsg_device(dev) (&(dev)->rdev)

static struct virtio_device *remoteproc_create_virtio(struct remoteproc *rproc,
        uint32_t index, uint32_t role, void (*reset)(struct virtio_device *))
{
    assert(*expected++ == 'V' && rproc == &proc && !index && !role && !reset);
    return failure == NO_VIRTIO ? NULL : &virtio;
}

static int rpmsg_init_vdev(struct rpmsg_virtio_device *dev, struct virtio_device *vdev,
        rpmsg_ns_bind_cb bind, struct metal_io_region *region, struct rpmsg_virtio_shm_pool *pool)
{
    assert(*expected++ == 'I' && live && dev == live && vdev == &virtio);
    assert(!bind && region == &io && pool);
    if (failure == INIT_FAILED)
        return -1;
    dev->vdev = vdev;
    return 0;
}

static void rpmsg_deinit_vdev(struct rpmsg_virtio_device *dev)
{
    assert(*expected++ == 'D' && live && dev == live);
}

static void remoteproc_remove_virtio(struct remoteproc *rproc, struct virtio_device *vdev)
{
    assert(*expected++ == 'R' && live && rproc == &proc && vdev == &virtio);
}

#include "platform_info.c"

static void check_cycle(enum failure_point point, const char *events)
{
    failure = point;
    expected = events;
    struct rpmsg_device *dev = platform_create_rpmsg_vdev(&proc, 0, 0, NULL, NULL);
    if (failure == SUCCESS) {
        assert(live && dev == &live->rdev);
        platform_release_rpmsg_vdev(dev, &proc);
    } else {
        assert(!dev);
    }
    assert(!live && !*expected);
}

int main(void)
{
    /* Allocate, create Virtio, Init, Deinit, Remove Virtio, Free. */
    for (unsigned i = 0; i < 100; ++i)
        check_cycle(SUCCESS, "AVIDRF");
    check_cycle(NO_MEMORY, "A");
    check_cycle(NO_IO, "AF");
    check_cycle(NO_VIRTIO, "AVF");
    check_cycle(INIT_FAILED, "AVIRF");
    check_cycle(SUCCESS, "AVIDRF");
    return 0;
}
