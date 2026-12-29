#!/vendor/bin/sh

LOG_TAG="link_telephony_dbs"
LOG_NAME="${0}:"

logi ()
{
    /system/bin/log -t $LOG_TAG -p i "$LOG_NAME $@"
}

OLD_DIR=/data/user_de/0/com.android.providers.telephony/databases
NEW_DIR=/data/data/com.android.providers.telephony/databases
PARENT_DIR=/data/data/com.android.providers.telephony

logi "Starting Link RIL Databases"

# Ensure the parent directory exists with the correct ownership so that
# the radio user can traverse into the symlink when the DB appears.
mkdir -p "$PARENT_DIR"
chown radio:radio "$PARENT_DIR"
chmod 0751 "$PARENT_DIR"

# Only recreate the symlink if missing or pointing elsewhere;
# qti_init_shell intentionally lacks unlink on radio_data_file:lnk_file.
if [ "$(readlink "$NEW_DIR" 2>/dev/null)" != "$OLD_DIR" ]; then
    rm -rf "$NEW_DIR" 2>/dev/null
    ln -s "$OLD_DIR" "$NEW_DIR"
    logi "Linked $NEW_DIR -> $OLD_DIR"
else
    logi "Already linked $NEW_DIR -> $OLD_DIR"
fi
