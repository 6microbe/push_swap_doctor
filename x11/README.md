# X11 headers (copy)

Copies of the X11 header files MiniLibX needs, so the window can be built on
machines where the X11 development package is not installed and there is no
sudo (like some 42 machines). They come from the X.Org projects libX11,
libXext and xorgproto, under the MIT/X11 license written at the top of each
file. Only the headers are here: the program links against the X11 libraries
already installed on the machine (libX11.so.6, libXext.so.6).
