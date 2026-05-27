#!/bin/sh
set -eu

SERVICE_NAME=myip-fcgi
INSTALL_DIR=/srv/fcgi
SYSTEMD_DIR=/etc/systemd/system

cd "$(dirname "$0")"

sudo install -d -m 0755 "$INSTALL_DIR"
sudo install -m 0755 "$SERVICE_NAME" "$INSTALL_DIR/$SERVICE_NAME"

sudo install -m 0644 "systemd/$SERVICE_NAME.service" "$SYSTEMD_DIR/$SERVICE_NAME.service"
sudo install -m 0644 "systemd/$SERVICE_NAME.socket" "$SYSTEMD_DIR/$SERVICE_NAME.socket"

if command -v systemctl >/dev/null 2>&1; then
	sudo systemctl daemon-reload
fi

printf 'Installed %s to %s/%s\n' "$SERVICE_NAME" "$INSTALL_DIR" "$SERVICE_NAME"
printf 'Installed systemd units to %s\n' "$SYSTEMD_DIR"
