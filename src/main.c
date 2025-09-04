#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <unistd.h>
#include <libgen.h>

#define MAX_PATH 1024
#define BACKUP_DIR_NAME ".backups"

// get current timestamp as string: YYYY-MM-DD-HHMM
void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d-%H%M", t);
}

// create directory if it doesn't exist
int create_dir(const char *path) {
    struct stat st = {0};
    if (stat(path, &st) == -1) {
        #ifdef _WIN32
            return mkdir(path);
        #else
            return mkdir(path, 0755);
        #endif
    }
    return 0;
}

// check if a path is a directory
int is_directory(const char *path) {
    struct stat st = {0};
    if (stat(path, &st) != 0) return 0;
    return S_ISDIR(st.st_mode);
}

// get home directory
char* get_home_dir() {
    char *home = getenv("HOME");
    if (!home) {
        fprintf(stderr, "Error: HOME environment variable not set.\n");
        exit(1);
    }
    return home;
}

// build full backup directory path
void build_backup_dir_path(const char *src_path, const char *timestamp, char *dest_path, size_t size) {
    char *home = get_home_dir();
    char *base = basename(strdup(src_path)); // Make a copy because basename may modify it

    snprintf(dest_path, size, "%s/%s/%s_%s", home, BACKUP_DIR_NAME, timestamp, base);
}

// write log file
void write_log_file(const char *backup_dir, const char *src_path, const char *timestamp) {
    char log_path[MAX_PATH];
    snprintf(log_path, sizeof(log_path), "%s/backup.log", backup_dir);

    FILE *log = fopen(log_path, "w");
    if (!log) {
        perror("Failed to create log file");
        return;
    }

    fprintf(log, "Backup created on: %s\n", timestamp);
    time_t now = time(NULL);
    fprintf(log, "System time: %s", ctime(&now)); // ctime adds newline
    fprintf(log, "Original location: %s\n", src_path);
    fprintf(log, "Backup path: %s\n", backup_dir);

    fclose(log);
    printf("Log written to %s\n", log_path);
}

// Main function
int main(int argc, char *argv[]) {
    // Check command format: bup take <file/dir>
    if (argc != 3 || strcmp(argv[1], "take") != 0) {
        fprintf(stderr, "Usage: %s take <file_or_directory>\n", argv[0]);
        return 1;
    }

    char *src_path = argv[2];

    // Check if source exists
    struct stat st = {0};
    if (stat(src_path, &st) == -1) {
        fprintf(stderr, "Error: Source '%s' does not exist or cannot be accessed.\n", src_path);
        return 1;
    }

    // Get home and create ~/.backups if not exists
    char *home = get_home_dir();
    char backup_root[MAX_PATH];
    snprintf(backup_root, sizeof(backup_root), "%s/%s", home, BACKUP_DIR_NAME);

    if (create_dir(backup_root) != 0) {
        fprintf(stderr, "Error: Could not create or access backup directory '%s'\n", backup_root);
        return 1;
    }

    // Generate timestamp
    char timestamp[20];
    get_timestamp(timestamp, sizeof(timestamp));

    // Build destination backup directory path
    char dest_dir[MAX_PATH];
    build_backup_dir_path(src_path, timestamp, dest_dir, sizeof(dest_dir));

    // Create the timestamped backup directory
    if (create_dir(dest_dir) != 0) {
        fprintf(stderr, "Error: Could not create backup directory '%s'\n", dest_dir);
        return 1;
    }

    // Use system `cp -r` to copy (handles files and dirs uniformly)
    char cmd[MAX_PATH * 2];
    snprintf(cmd, sizeof(cmd), "cp -r '%s' '%s'", src_path, dest_dir);

    printf("Backing up '%s' to '%s'...\n", src_path, dest_dir);

    int result = system(cmd);
    if (result != 0) {
        fprintf(stderr, "Error: Backup failed during copy.\n");
        // Optionally delete the empty backup folder
        snprintf(cmd, sizeof(cmd), "rmdir '%s'", dest_dir);
        system(cmd);
        return 1;
    }

    // Adjust destination: if src is a file, cp puts it inside, but we want contents in root
    // However, `cp -r dir dest_dir` puts contents of dir into dest_dir.
    // But `cp -r file dest_dir` creates dest_dir/file — which is what we want.
    // So we don't need to move anything.

    // Write log
    write_log_file(dest_dir, src_path, timestamp);

    printf("Backup completed: %s\n", dest_dir);
    return 0;
}
