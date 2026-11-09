#!/system/bin/sh

export TMP_PATH=@WORK_DIRECTORY@

# The work directory is the /dev runtime directory. It may be a tmpfs that zygisk-init.sh
# mounted as a fallback when it could not relabel the /dev directory, so drop that mount
# first (a no-op when nothing is mounted there).
umount "$TMP_PATH" 2>/dev/null
rm -rf $TMP_PATH

# Persistent settings live on /data/system/nyazygisk, and the pre-2.5 location was
# /data/adb/nyazygisk. Remove both.
rm -rf /data/system/nyazygisk
rm -rf /data/adb/nyazygisk
