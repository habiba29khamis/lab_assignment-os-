#!/bin/bash

# Default values
SOURCE_DIR=""
BACKUP_DEST=""
INTERVAL=3600  # 1 hour in seconds
MAX_BACKUPS=5

# Function to show usage
usage() {
    echo "Usage: $0 -s <source> -d <destination> [-i <interval>] [-c <count>]"
    echo "  -s: Source directory to backup"
    echo "  -d: Destination directory for backups"
    echo "  -i: Time interval between backups in seconds (default: 3600)"
    echo "  -c: Maximum number of backups to keep (default: 5)"
    exit 1
}

# Parse command line arguments
while getopts "s:d:i:c:" opt; do
    case $opt in
        s) SOURCE_DIR="$OPTARG" ;;
        d) BACKUP_DEST="$OPTARG" ;;
        i) INTERVAL="$OPTARG" ;;
        c) MAX_BACKUPS="$OPTARG" ;;
        *) usage ;;
    esac
done

# Validate required parameters
if [ -z "$SOURCE_DIR" ] || [ -z "$BACKUP_DEST" ]; then
    usage
fi

# Create backup destination if it doesn't exist
mkdir -p "$BACKUP_DEST"

# Backup function
create_backup() {
    local timestamp=$(date +"%Y%m%d_%H%M%S")
    local backup_name="backup_${timestamp}.tar.gz"
    
    echo "Creating backup: $backup_name"
    tar -czf "${BACKUP_DEST}/${backup_name}" -C "$(dirname "$SOURCE_DIR")" "$(basename "$SOURCE_DIR")"
    
    # Remove old backups
    cleanup_backups
}

# Cleanup function
cleanup_backups() {
    # List backups sorted by time, keep only the newest MAX_BACKUPS
    cd "$BACKUP_DEST"
    ls -t backup_*.tar.gz 2>/dev/null | tail -n +$((MAX_BACKUPS + 1)) | xargs -r rm -f
}

# Main loop
echo "Starting backup service..."
echo "Source: $SOURCE_DIR"
echo "Destination: $BACKUP_DEST"
echo "Interval: $INTERVAL seconds"
echo "Max backups: $MAX_BACKUPS"

while true; do
    create_backup
    sleep "$INTERVAL"
done