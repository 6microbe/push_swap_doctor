/************************************************************

Copyright 1989, 1998  The Open Group

Permission to use, copy, modify, distribute, and sell this software and its
documentation for any purpose is hereby granted without fee, provided that
the above copyright notice appear in all copies and that both that
copyright notice and this permission notice appear in supporting
documentation.

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
OPEN GROUP BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN
AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

Except as contained in this notice, the name of The Open Group shall not be
used in advertising or otherwise to promote the sale, use or other dealings
in this Software without prior written authorization from The Open Group.

********************************************************/

#ifndef _XSHM_H_
#define _XSHM_H_ 
#include <X11/Xfuncproto.h>
#include <X11/extensions/shm.h>
#ifndef _XSHM_SERVER_
typedef unsigned long ShmSeg;
typedef struct {
    int type;
    unsigned long serial;
    Bool send_event;
    Display *display;
    Drawable drawable;
    int major_code;
    int minor_code;
    ShmSeg shmseg;
    unsigned long offset;
} XShmCompletionEvent;
typedef struct {
    ShmSeg shmseg;
    int shmid;
    char *shmaddr;
    Bool readOnly;
} XShmSegmentInfo;
_XFUNCPROTOBEGIN
Bool XShmQueryExtension(
    Display*
);
int XShmGetEventBase(
    Display*
);
Bool XShmQueryVersion(
    Display* ,
    int* ,
    int* ,
    Bool*
);
int XShmPixmapFormat(
    Display*
);
Bool XShmAttach(
    Display* ,
    XShmSegmentInfo*
);
Bool XShmDetach(
    Display* ,
    XShmSegmentInfo*
);
Bool XShmPutImage(
    Display* ,
    Drawable ,
    GC ,
    XImage* ,
    int ,
    int ,
    int ,
    int ,
    unsigned int ,
    unsigned int ,
    Bool
);
Bool XShmGetImage(
    Display* ,
    Drawable ,
    XImage* ,
    int ,
    int ,
    unsigned long
);
XImage *XShmCreateImage(
    Display* ,
    Visual* ,
    unsigned int ,
    int ,
    char* ,
    XShmSegmentInfo* ,
    unsigned int ,
    unsigned int
);
Pixmap XShmCreatePixmap(
    Display* ,
    Drawable ,
    char* ,
    XShmSegmentInfo* ,
    unsigned int ,
    unsigned int ,
    unsigned int
);
_XFUNCPROTOEND
#endif
#endif
