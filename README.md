# GClone

`gclone` is a command-line tool written in C that allows you to perform **selective clones** (sparse checkout) of specific folders from a Git repository using GitHub (or any Git provider).

Instead of cloning an entire massive repository, `gclone` initializes a local directory and pulls only the specific folder you need.

## 🚀 Features

- **Selective Clone**: Only download the directory you need.
- **Sparse Checkout**: Uses Git's native sparse-checkout feature.
- **Branch Support**: Specify a specific branch (defaults to `main`).
- **Ease of Use**: Simple command-line interface.

## 📋 Requirements

- [Git](https://git-scm.com/)
- [GCC](https://gcc.gnu.org/) (for compilation)

## 🛠️ Installation

You can install `gclone` using the provided installation script:

```bash
git clone <repository_url_of_gclone>
cd gclone
chmod +x install.sh
./install.sh
```

The script will compile `gclone.c` and move the binary to `/usr/local/bin/gclone`.

## 📖 Usage

```bash
gclone <repo_url> <remote_folder> <local_dir> [branch]
```

### Parameters:

1. `<repo_url>`: The URL of the Git repository.
2. `<remote_folder>`: The path to the folder inside the repository you want to clone.
3. `<local_dir>`: The name/path of the local directory where the files will be saved.
4. `[branch]` (Optional): The branch to pull from (default is `main`).

### Example:

To clone the `src` folder from a repository:

```bash
gclone https://github.com/user/project src project-src
```

## 🔄 Updates and Rollbacks

After cloning, you can navigate to your local directory and perform standard Git operations:

- **Update**: `git pull origin <branch>`
- **Rollback**: Use `git log --oneline` to find a hash and `git checkout <hash>` to rollback.

## 📜 License

This project is open-source. See the source code for more details.
