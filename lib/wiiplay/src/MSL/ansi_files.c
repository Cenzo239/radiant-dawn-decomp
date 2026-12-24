#include <internal/file_io.h>

/* FE10 port: the standard streams are defined here, as in the original object (the public source
   only declares them; types from file_io.h). */
#define CONSOLE_BUFFER_SIZE 0x100

enum { _must_exist = 0 };
enum { _read = 1, _write = 2 };
enum { _unbuffered = 0, _line_buffered = 1 };
enum { _console_file = 2 };

int __read_console(__file_handle, unsigned char*, unsigned long*, void*);
int __write_console(__file_handle, unsigned char*, unsigned long*, void*);
int __close_console(__file_handle);

static unsigned char stdin_buff[CONSOLE_BUFFER_SIZE];
static unsigned char stdout_buff[CONSOLE_BUFFER_SIZE];
static unsigned char stderr_buff[CONSOLE_BUFFER_SIZE];

/* stdin, stdout, stderr and the end of the list */
FILE __files[4] = {
    {0, {_must_exist, _read, _line_buffered, _console_file, 0, 0}, {0, 0, 0, 0}, 0, 0, 0, {0, 0}, {0, 0}, 0,
     stdin_buff, CONSOLE_BUFFER_SIZE, stdin_buff, 0, 0, 0, 0, NULL, __read_console, __write_console, __close_console,
     NULL, &__files[1]},
    {1, {_must_exist, _write, _line_buffered, _console_file, 0, 0}, {0, 0, 0, 0}, 0, 0, 0, {0, 0}, {0, 0}, 0,
     stdout_buff, CONSOLE_BUFFER_SIZE, stdout_buff, 0, 0, 0, 0, NULL, __read_console, __write_console, __close_console,
     NULL, &__files[2]},
    {2, {_must_exist, _write, _unbuffered, _console_file, 0, 0}, {0, 0, 0, 0}, 0, 0, 0, {0, 0}, {0, 0}, 0,
     stderr_buff, CONSOLE_BUFFER_SIZE, stderr_buff, 0, 0, 0, 0, NULL, __read_console, __write_console, __close_console,
     NULL, &__files[3]},
};

void free(void*);

void __close_all(void) {
    FILE* file;
    FILE* old_file;

    file = __files;
    while (file != NULL) {

        if (file->mode.file_kind != 0) {
            fclose(file);
        }

        old_file = file;
        file = old_file->next_file_struct;

        if (old_file->is_dynamically_allocated) {
            free(old_file);
        } else {
            old_file->mode.file_kind = 3;

            if (file != NULL && file->is_dynamically_allocated) {
                old_file->next_file_struct = NULL;
            }
        }
    }
}

int __flush_all(void) {
    int result = 0;
    FILE* file;

    for (file = __files; file != NULL; file = file->next_file_struct) {
        if (file->mode.file_kind != 0 && fflush(file) != 0) {
            result = -1;
        }
    }

    return result;
}
