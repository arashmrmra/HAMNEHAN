#include <stdlib.h>
#include <string.h>

#include "vfs.h"

void vfs_init(VFS *vfs)
{
    if (vfs == NULL)
        return;

    memset(vfs, 0, sizeof(VFS));

    vfs->next_id = 1;
}

VFSStatus vfs_create(VFS *vfs, const char *name)
{
    if (vfs == NULL || name == NULL || name[0] == '\0')
        return VFS_INVALID_ARGUMENT;

    if (vfs->file_count >= VFS_MAX_FILES)
        return VFS_NO_SPACE;

    for (size_t i = 0; i < VFS_MAX_FILES; i++) {
        if (vfs->files[i].name != NULL &&
            strcmp(vfs->files[i].name, name) == 0) {
            return VFS_FILE_EXISTS;
        }
    }

    if (vfs->next_id == 0)
        return VFS_NO_SPACE;

    size_t name_size = strlen(name) + 1;
    char *name_copy = malloc(name_size);

    if (name_copy == NULL)
        return VFS_ERROR;

    memcpy(name_copy, name, name_size);

    for (size_t i = 0; i < VFS_MAX_FILES; i++) {
        if (vfs->files[i].name == NULL) {
            VFSFile *file = &vfs->files[i];

            file->id = vfs->next_id++;
            file->name = name_copy;
            file->data = NULL;
            file->size = 0;
            file->capacity = 0;

            vfs->file_count++;

            return VFS_OK;
        }
    }

    free(name_copy);
    return VFS_NO_SPACE;
}

VFSStatus vfs_delete(VFS *vfs, const char *name)
{
	if (vfs == NULL || name == NULL || name[0] == '\0')
		return VFS_INVALID_ARGUMENT;

	for (size_t i = 0; i < VFS_MAX_FILES; i++) {
		char *filename = vfs->files[i].name;

		if (filename == NULL)
			continue;

		if (strcmp(name, filename) == 0) {
			VFSFile *file = &vfs->files[i];

			file->id = 0;

			free(file->name);
			file->name = NULL;

			free(file->data);
			file->data = NULL;
			
			file->size = 0;
			file->capacity = 0;

			vfs->file_count--;

			return VFS_OK;
		}
	}

	return VFS_FILE_NOT_FOUND;
}

VFSStatus vfs_write(VFS *vfs, const char *name, const void *data, size_t size)
{
    if (vfs == NULL || name == NULL || name[0] == '\0')
        return VFS_INVALID_ARGUMENT;

    if (size > 0 && data == NULL)
        return VFS_INVALID_ARGUMENT;

    for (size_t i = 0; i < VFS_MAX_FILES; i++) {
        VFSFile *file = &vfs->files[i];

        if (file->name == NULL)
            continue;

        if (strcmp(name, file->name) == 0) {

            uint8_t *newdata = NULL;

            if (size > 0) {
                newdata = malloc(size);

                if (newdata == NULL)
                    return VFS_ERROR;

                memcpy(newdata, data, size);
            }

            free(file->data);

            file->data = newdata;
            file->size = size;
            file->capacity = size;

            return VFS_OK;
        }
    }

    return VFS_FILE_NOT_FOUND;
}

void vfs_shutdown(VFS *vfs)
{
    if (vfs == NULL)
        return;

    for (size_t i = 0; i < VFS_MAX_FILES; i++) {
        free(vfs->files[i].name);
        free(vfs->files[i].data);
    }

    memset(vfs, 0, sizeof(VFS));
}
