#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void usage(char *prog_name) {
    printf("Usage: %s <repo_url> <remote_folder> <local_dir> [branch]\n", prog_name);
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        usage(argv[0]);
    }

    char *repo_url = argv[1];
    char *folder_path = argv[2];
    char *target_dir = argv[3];
    char *branch = (argc == 5) ? argv[4] : "main";

    char cmd[1024];

    printf("--- Starting Selective Clone ---\n");

    /* Create target directory */
    struct stat st = {0};
    if (stat(target_dir, &st) == -1) {
        if (mkdir(target_dir, 0700) != 0) {
            perror("Error creating directory");
            return 1;
        }
    }

    if (chdir(target_dir) != 0) {
        perror("Error accessing directory");
        return 1;
    }

    /* Initialize Git and Sparse Checkout */
    printf("Configuring Git in %s...\n", target_dir);
    
    system("git init > /dev/null");
    
    snprintf(cmd, sizeof(cmd), "git remote add -f origin %s", repo_url);
    system(cmd);

    system("git config core.sparseCheckout true");

    /* Define folder in sparse-checkout */
    snprintf(cmd, sizeof(cmd), "echo \"%s/*\" >> .git/info/sparse-checkout", folder_path);
    system(cmd);

    /* Pull files */
    printf("Fetching files from branch [%s]...\n", branch);
    snprintf(cmd, sizeof(cmd), "git pull origin %s", branch);
    
    if (system(cmd) == 0) {
        printf("\n--- Success! ---\n");
        printf("Folder: %s\nLocal: %s\n", folder_path, target_dir);
        printf("\nTo update: cd %s && git pull origin %s\n", target_dir, branch);
        printf("To rollback: cd %s && git log --oneline then git checkout <hash>\n", target_dir);
    } else {
        printf("\nError performing pull. Check URL and Branch.\n");
        return 1;
    }

    return 0;
}