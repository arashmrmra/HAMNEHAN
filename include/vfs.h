#ifndef HAMNEHAN_VFS_H
#define HAMNEHAN_VFS_H

#include <stdint.h>
#include <stddef.h>
#include <stdint.h>

#define VFS_MAX_FILES 64

typedef struct {
    uint32_t id;

    char *name;

    uint8_t *data;

    size_t size;
    size_t capacity;

} VFSFile;

typedef struct {
    VFSFile files[VFS_MAX_FILES];

    size_t file_count;
    uint32_t next_id;

} VFS;

typedef enum {
    VFS_OK,
    VFS_ERROR,
    VFS_INVALID_ARGUMENT,
    VFS_FILE_EXISTS,
    VFS_FILE_NOT_FOUND, 
    VFS_NO_SPACE
} VFSStatus;

void vfs_init(VFS *vfs);

VFSStatus vfs_create(VFS *vfs, const char *name);

VFSStatus vfs_delete(VFS *vfs, const char *name);

VFSStatus vfs_write(VFS *vfs, const char *name, const void *data, size_t size);

void vfs_shutdown(VFS *vfs);

#endif