## bup 📥

**bup** is a lightweight, command line based backup utility for Linux, that lets you quickly take backups of files and directories.

#### Packages
- Automatic timestamped backups: `~/.backups/2025-09-04-1115_Documents/`
- Includes a log file with backup time and original path
- Lightweight and written in C
- No dependencies, uses standard Unix tools

```
# build
make

# run
./bup take ~/Documents

# install system wide
sudo make install

# now use it globally
bup take ~/notes.txt
man bup

# clean up binary
make clean
```
