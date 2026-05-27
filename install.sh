#!/usr/bin/zsh

sudo systemctl stop myip-fcgi.socket
sudo systemctl stop myip-fcgi.service
sudo systemctl disable myip-fcgi.service
sudo cp myip-fcgi.service /usr/lib/systemd/system
sudo cp myip-fcgi.socket /usr/lib/systemd/system
sudo mkdir -p /usr/share/nginx/fcgi
sudo cp myip.cgi /usr/share/nginx/fcgi
sudo systemctl --system daemon-reload
sudo systemctl enable --now myip-fcgi.socket
