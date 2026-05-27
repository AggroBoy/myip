myip
======

An fCGI script that returns the client IP address. Running my own beats
hammering someone else's service.

The service is intended to run under systemd socket activation. systemd owns
`/run/fcgi/myip.sock` and starts `myip-fcgi.service` with the listening socket
inherited by the FastCGI process. Configure nginx to pass FastCGI requests to:

```
unix:/run/fcgi/myip.sock
```

The included systemd units assume Debian-style nginx ownership and run the
service/socket as `www-data`.

Note that the install script assumes your servers look a lot like mine, and
could easily cause damage if used carelessly. You probably shouldn't use it
unless you're very sure it meets your needs. It's only a convenience anyway;
this is about as simple as fCGI gets - just wire up myip.cgi to your webserver
as you would any other fCGI script.

Testing happens on the target host:

```
make
sudo ./install.sh
systemctl status myip-fcgi.socket
```

Then hit the nginx endpoint and confirm it returns the requester IP address as
plain text.
