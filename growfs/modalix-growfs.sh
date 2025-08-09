#!/bin/sh
set -eu  # removed pipefail

# Extract boot device from /proc/cmdline
BOOT_DEVICE=$(grep -o 'root=/dev/mmcblk[0-9]' /proc/cmdline | sed 's/root=//')

if [ -z "$BOOT_DEVICE" ]; then
    echo "Error: Unable to determine boot device from /proc/cmdline."
    exit 1
fi

DATA_PARTITION="${BOOT_DEVICE}p6"
DISK_DEVICE="${BOOT_DEVICE}"
MOUNT_POINT="/data"

echo "Detected boot device: ${BOOT_DEVICE}"
echo "Target partition: ${DATA_PARTITION}"

if ! blkid "${DATA_PARTITION}" > /dev/null 2>&1; then
    echo "Error: ${DATA_PARTITION} not found!"
    exit 1
fi

if mount | grep -q "/data"; then
    echo "Unmounting /data..."
    umount "${DATA_PARTITION}" || { echo "Error: Failed to unmount /data"; exit 1; }
else
    echo "/data is already unmounted. Skipping unmount step."
fi

printf "Fix\n" | parted ---pretend-input-tty "${DISK_DEVICE}" print
sleep 5
partprobe "${DISK_DEVICE}"
sync

echo "Resizing /data partition..."
parted -s "${DISK_DEVICE}" resizepart 6 100% || {
    echo "Error: Unable to resize partition. Exiting."
    exit 1
}

partprobe "${DISK_DEVICE}" || echo 1 > "/sys/class/block/${DATA_PARTITION}/device/rescan"

echo "Resizing filesystem on ${DATA_PARTITION}..."
resize2fs "${DATA_PARTITION}"

echo "Remounting ${MOUNT_POINT}..."
mount "${DATA_PARTITION}" "${MOUNT_POINT}"

df -h "${MOUNT_POINT}"

echo "Disabling modalix-growfs.service to prevent re-running..."
systemctl disable modalix-growfs.service
