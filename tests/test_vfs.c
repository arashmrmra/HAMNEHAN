#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "vfs.h"


static void test_vfs_create(void)
{
    VFS vfs;

    vfs_init(&vfs);

    assert(vfs_create(&vfs, "hello.txt") == VFS_OK);
    assert(vfs.file_count == 1);

    assert(vfs.files[0].id == 1);
    assert(vfs.files[0].name != NULL);

    assert(vfs_create(&vfs, "hello.txt") == VFS_FILE_EXISTS);
    assert(vfs.file_count == 1);

    assert(vfs_create(&vfs, NULL) == VFS_INVALID_ARGUMENT);
    assert(vfs_create(&vfs, "") == VFS_INVALID_ARGUMENT);

    vfs_shutdown(&vfs);
}

static void test_vfs_capacity(void)
{
    VFS vfs;

    vfs_init(&vfs);

    char name[32];

    for (size_t i = 0; i < VFS_MAX_FILES; i++) {
        snprintf(name, sizeof(name), "file%zu.txt", i);

        assert(vfs_create(&vfs, name) == VFS_OK);
    }


    snprintf(name, sizeof(name), "file%zu.txt", (size_t) VFS_MAX_FILES);

    assert(vfs_create(&vfs, name) == VFS_NO_SPACE);

    assert(vfs.file_count == VFS_MAX_FILES);

    vfs_shutdown(&vfs);

}

static void test_vfs_write(void)
{
    VFS vfs;
    
    vfs_init(&vfs);

    vfs_create(&vfs, "hello.txt");

    const char message[] = "Hello HAMNEHAN!";

    assert(vfs_write(&vfs, "hello.txt",
                    message, sizeof(message)) == VFS_OK);

    assert(vfs.files[0].size == sizeof(message));
    assert(memcmp(vfs.files[0].data, message, sizeof(message)) == 0);

    vfs_shutdown(&vfs);
}

static void test_vfs_write_replace(void)
{
    VFS vfs;
    vfs_init(&vfs);

    assert(vfs_create(&vfs, "test.txt") == VFS_OK);

    const char first[] = "Hello";
    const char second[] = "Hello HAMNEHAN";

    assert(vfs_write(&vfs, "test.txt",
                     first, sizeof(first)) == VFS_OK);

    assert(vfs_write(&vfs, "test.txt",
                     second, sizeof(second)) == VFS_OK);

    assert(vfs.files[0].size == sizeof(second));

    assert(memcmp(vfs.files[0].data,
                  second, sizeof(second)) == 0);

    vfs_shutdown(&vfs);
}

static void test_vfs_write_empty(void)
{
    VFS vfs;
    vfs_init(&vfs);

    assert(vfs_create(&vfs, "empty.txt") == VFS_OK);

    const char message[] = "Hello";

    assert(vfs_write(&vfs, "empty.txt",
                     message, sizeof(message)) == VFS_OK);

    assert(vfs_write(&vfs, "empty.txt",
                     NULL, 0) == VFS_OK);

    assert(vfs.files[0].size == 0);
    assert(vfs.files[0].data == NULL);
    assert(vfs.files[0].capacity == 0);

    vfs_shutdown(&vfs);
}

static void test_vfs_write_not_found(void)
{
    VFS vfs;
    vfs_init(&vfs);

    const char message[] = "Hello HAMNEHAN";

    assert(vfs_write(&vfs, "missing.txt",
                     message, sizeof(message)) == VFS_FILE_NOT_FOUND);

    assert(vfs.file_count == 0);

    vfs_shutdown(&vfs);
}

int main(void)
{
    VFS vfs;

    vfs_init(&vfs);

    assert(vfs.file_count == 0);

    for (size_t i = 0; i < VFS_MAX_FILES; i++) {
        assert(vfs.files[i].id == 0);
        assert(vfs.files[i].name == NULL);
        assert(vfs.files[i].data == NULL);
        assert(vfs.files[i].size == 0);
        assert(vfs.files[i].capacity == 0);
    }

    puts("PASS: VFS init");
    
    vfs_shutdown(&vfs);

    test_vfs_create();
    puts("PASS: VFS create");
    
    test_vfs_capacity();
    puts("PASS: VFS capacity");

    test_vfs_write();
    puts("PASS: VFS write");

    test_vfs_write_replace();
    puts("PASS: VFS write replace");

    test_vfs_write_empty();
    puts("PASS: VFS test empty");

    test_vfs_write_not_found();
    puts("PASS: VFS write not found");
    
    puts("VFS test passed!");

    return 0;
}