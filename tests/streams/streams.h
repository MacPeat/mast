// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// The classes of msvcirt.dll as a program of that time sees them: names and arguments from Microsoft's reference and from the DLL's
// exports, and the members' places as measured from outside on Microsoft's msvcirt.dll 6.0.8168.0 (see run.sh).
#pragma once
#define API __declspec(dllimport)
struct _iobuf { char *at; int left; char *base; int flag, file, one, size; char *name; };
typedef struct _iobuf FILE;
struct _CRT_CRITICAL_SECTION { void *debug; int locks, depth; void *owner, *semaphore, *spin; };
class ios; class istream; class ostream;
typedef long streampos, streamoff;
typedef int filedesc;

class API streambuf;
class API ios {
public:
    enum io_state { goodbit = 0, eofbit = 1, failbit = 2, badbit = 4 };
    enum open_mode { in = 1, out = 2, ate = 4, app = 8, trunc = 16, nocreate = 32, noreplace = 64, binary = 128 };
    enum seek_dir { beg, cur, end };
    enum { skipws = 1, left = 2, right = 4, internal = 8, dec = 16, oct = 32, hex = 64, showbase = 128, showpoint = 256, uppercase = 512, showpos = 1024,
        scientific = 2048, fixed = 4096, unitbuf = 8192, stdio = 16384 };
    static const long basefield, adjustfield, floatfield;
    ios(streambuf *);
    virtual ~ios();
    long flags() const; long flags(long); long setf(long, long); long setf(long); long unsetf(long);
    int width() const; int width(int); ostream *tie(ostream *); ostream *tie() const; char fill() const; char fill(char);
    int precision(int); int precision() const; int rdstate() const; void clear(int = 0);
    operator void *() const; int operator!() const; int good() const; int eof() const; int fail() const; int bad() const;
    streambuf *rdbuf() const; long &iword(int) const; void *&pword(int) const;
    static long bitalloc(); static int xalloc(); static void sync_with_stdio();
    void __cdecl setlock(); void __cdecl clrlock(); void __cdecl lock(); void __cdecl unlock(); void __cdecl lockbuf(); void __cdecl unlockbuf();
    void delbuf(int); int delbuf() const;
protected:
    ios(); ios(const ios &); ios &operator=(const ios &); void init(streambuf *);
    streambuf *bp; int state, unknown[4], deletes; ostream *tied; long format; int digits; char filler; int wide;
    int locking; _CRT_CRITICAL_SECTION section;
    _CRT_CRITICAL_SECTION *lockptr();
    static void __cdecl lockc(); static void __cdecl unlockc();
};
class API streambuf {
public:
    virtual ~streambuf();
    int in_avail() const; int out_waiting() const; int sgetc(); int snextc(); int sbumpc(); void stossc(); int sputbackc(char); int sputc(int);
    int sputn(const char *, int); int sgetn(char *, int);
    virtual int sync(); virtual streambuf *setbuf(char *, int); virtual streampos seekoff(streamoff, ios::seek_dir, int = 3);
    virtual streampos seekpos(streampos, int = 3); virtual int xsputn(const char *, int); virtual int xsgetn(char *, int);
    virtual int overflow(int = -1) = 0; virtual int underflow() = 0; virtual int pbackfail(int);
    void dbp(); void setlock(); void clrlock(); void lock(); void unlock();
    streambuf(const streambuf &); streambuf &operator=(const streambuf &);
protected:
    streambuf(); streambuf(char *, int);
    char *base() const; char *ebuf() const; char *pbase() const; char *pptr() const; char *epptr() const; char *eback() const; char *gptr() const; char *egptr() const;
    int blen() const; void setp(char *, char *); void setg(char *, char *, char *); void pbump(int); void gbump(int); void setb(char *, char *, int = 0);
    int unbuffered() const; void unbuffered(int); int allocate(); virtual int doallocate();
    int owned, bare, last; char *begins, *ends, *put, *puts, *putend, *back, *gets, *getend; int locking; _CRT_CRITICAL_SECTION section;
    _CRT_CRITICAL_SECTION *lockptr();
};
class API istream : virtual public ios {
public:
    istream(streambuf *); virtual ~istream();
    int ipfx(int = 0); void isfx();
    istream &operator>>(istream &(__cdecl *f)(istream &)); istream &operator>>(ios &(__cdecl *f)(ios &));
    istream &operator>>(char *); istream &operator>>(unsigned char *); istream &operator>>(signed char *);
    istream &operator>>(char &); istream &operator>>(unsigned char &); istream &operator>>(signed char &);
    istream &operator>>(short &); istream &operator>>(unsigned short &); istream &operator>>(int &); istream &operator>>(unsigned &);
    istream &operator>>(long &); istream &operator>>(unsigned long &); istream &operator>>(float &); istream &operator>>(double &);
    istream &operator>>(long double &); istream &operator>>(streambuf *);
    int get(); istream &get(char *, int, char = '\n'); istream &get(unsigned char *, int, char = '\n'); istream &get(signed char *, int, char = '\n');
    istream &get(char &); istream &get(unsigned char &); istream &get(signed char &); istream &get(streambuf &, char = '\n');
    istream &getline(char *, int, char = '\n'); istream &getline(unsigned char *, int, char = '\n'); istream &getline(signed char *, int, char = '\n');
    istream &ignore(int = 1, int = -1); istream &read(char *, int); istream &read(unsigned char *, int); istream &read(signed char *, int);
    int gcount() const; int peek(); istream &putback(char); int sync(); istream &seekg(streampos); istream &seekg(streamoff, ios::seek_dir); streampos tellg();
    void eatwhite();
protected:
    istream(); istream(const istream &); istream &operator=(streambuf *); istream &operator=(const istream &);
    istream &get(char *, int, int);
    int unread, counted;
};
class API ostream : virtual public ios {
public:
    ostream(streambuf *); virtual ~ostream();
    ostream &flush(); int opfx(); void osfx();
    ostream &operator<<(ostream &(__cdecl *f)(ostream &)); ostream &operator<<(ios &(__cdecl *f)(ios &));
    ostream &operator<<(const char *); ostream &operator<<(const unsigned char *); ostream &operator<<(const signed char *);
    ostream &operator<<(char); ostream &operator<<(unsigned char); ostream &operator<<(signed char); ostream &operator<<(short); ostream &operator<<(unsigned short);
    ostream &operator<<(int); ostream &operator<<(unsigned); ostream &operator<<(long); ostream &operator<<(unsigned long); ostream &operator<<(float);
    ostream &operator<<(double); ostream &operator<<(long double); ostream &operator<<(const void *); ostream &operator<<(streambuf *);
    ostream &put(char); ostream &put(unsigned char); ostream &put(signed char);
    ostream &write(const char *, int); ostream &write(const unsigned char *, int); ostream &write(const signed char *, int);
    ostream &seekp(streampos); ostream &seekp(streamoff, ios::seek_dir); streampos tellp();
protected:
    ostream(); ostream(const ostream &); ostream &operator=(streambuf *); ostream &operator=(const ostream &);
    int unknown;
};
class API iostream : public istream, public ostream {
public:
    iostream(streambuf *); virtual ~iostream();
protected:
    iostream(); iostream(const iostream &); iostream &operator=(streambuf *); iostream &operator=(iostream &);
};
class API istream_withassign : public istream {
public:
    istream_withassign(); istream_withassign(streambuf *); istream_withassign(const istream_withassign &); ~istream_withassign();
    istream &operator=(const istream &); istream &operator=(streambuf *); istream_withassign &operator=(const istream_withassign &);
};
class API ostream_withassign : public ostream {
public:
    ostream_withassign(); ostream_withassign(streambuf *); ostream_withassign(const ostream_withassign &); ~ostream_withassign();
    ostream &operator=(const ostream &); ostream &operator=(streambuf *); ostream_withassign &operator=(const ostream_withassign &);
};
extern API istream_withassign cin;
extern API ostream_withassign cout, cerr, clog;
API ostream &__cdecl flush(ostream &); API ostream &__cdecl endl(ostream &); API ostream &__cdecl ends(ostream &);
API ios &__cdecl dec(ios &); API ios &__cdecl hex(ios &); API ios &__cdecl oct(ios &); API istream &__cdecl ws(istream &);

class API filebuf : public streambuf {
public:
    static const int openprot, sh_none, sh_read, sh_write, binary, text;
    filebuf(); filebuf(filedesc); filebuf(filedesc, char *, int); filebuf(const filebuf &); ~filebuf(); filebuf &operator=(const filebuf &);
    filebuf *attach(filedesc); filedesc fd() const; int is_open() const; filebuf *open(const char *, int, int = filebuf::openprot); filebuf *close();
    int setmode(int = filebuf::text);
    virtual int overflow(int = -1); virtual int underflow(); virtual streambuf *setbuf(char *, int); virtual streampos seekoff(streamoff, ios::seek_dir, int); virtual int sync();
protected:
    filedesc file; int opened;
};
class API ifstream : public istream {
public:
    ifstream(); ifstream(const char *, int = ios::in, int = filebuf::openprot); ifstream(filedesc); ifstream(filedesc, char *, int); ifstream(const ifstream &); ~ifstream();
    streambuf *setbuf(char *, int); filebuf *rdbuf() const; void attach(filedesc); filedesc fd() const; int is_open() const;
    void open(const char *, int = ios::in, int = filebuf::openprot); void close(); int setmode(int = filebuf::text); ifstream &operator=(const ifstream &);
};
class API ofstream : public ostream {
public:
    ofstream(); ofstream(const char *, int = ios::out, int = filebuf::openprot); ofstream(filedesc); ofstream(filedesc, char *, int); ofstream(const ofstream &); ~ofstream();
    streambuf *setbuf(char *, int); filebuf *rdbuf() const; void attach(filedesc); filedesc fd() const; int is_open() const;
    void open(const char *, int = ios::out, int = filebuf::openprot); void close(); int setmode(int = filebuf::text); ofstream &operator=(const ofstream &);
};
class API fstream : public iostream {
public:
    fstream(); fstream(const char *, int, int = filebuf::openprot); fstream(filedesc); fstream(filedesc, char *, int); fstream(const fstream &); ~fstream();
    streambuf *setbuf(char *, int); filebuf *rdbuf() const; void attach(filedesc); filedesc fd() const; int is_open() const;
    void open(const char *, int, int = filebuf::openprot); void close(); int setmode(int = filebuf::text); fstream &operator=(fstream &);
};
class API strstreambuf : public streambuf {
public:
    strstreambuf(); strstreambuf(int); strstreambuf(char *, int, char * = 0); strstreambuf(unsigned char *, int, unsigned char * = 0);
    strstreambuf(void *(__cdecl *a)(long), void (__cdecl *f)(void *)); strstreambuf(const strstreambuf &); ~strstreambuf(); strstreambuf &operator=(const strstreambuf &);
    void freeze(int = 1); char *str();
    virtual int overflow(int); virtual int underflow(); virtual streambuf *setbuf(char *, int); virtual streampos seekoff(streamoff, ios::seek_dir, int); virtual int sync();
protected:
    virtual int doallocate();
    int dynamic, step, unknown, kept; void *(__cdecl *allocates)(long); void (__cdecl *frees)(void *);
};
class API istrstream : public istream {
public:
    istrstream(char *); istrstream(char *, int); istrstream(const istrstream &); ~istrstream(); strstreambuf *rdbuf() const; char *str(); istrstream &operator=(const istrstream &);
};
class API ostrstream : public ostream {
public:
    ostrstream(); ostrstream(char *, int, int = ios::out); ostrstream(const ostrstream &); ~ostrstream(); int pcount() const; strstreambuf *rdbuf() const; char *str();
    ostrstream &operator=(const ostrstream &);
};
class API strstream : public iostream {
public:
    strstream(); strstream(char *, int, int); strstream(const strstream &); ~strstream(); int pcount() const; strstreambuf *rdbuf() const; char *str(); strstream &operator=(strstream &);
};
class API stdiobuf : public streambuf {
public:
    stdiobuf(FILE *); stdiobuf(const stdiobuf &); ~stdiobuf(); FILE *stdiofile(); int setrwbuf(int, int); stdiobuf &operator=(const stdiobuf &);
    virtual int overflow(int = -1); virtual int underflow(); virtual int pbackfail(int); virtual int sync(); virtual streampos seekoff(streamoff, ios::seek_dir, int);
protected:
    FILE *stream;
};
class API stdiostream : public iostream {
public:
    stdiostream(FILE *); stdiostream(const stdiostream &); ~stdiostream(); stdiobuf *rdbuf() const; stdiostream &operator=(stdiostream &);
};
class API Iostream_init {
public:
    Iostream_init(); Iostream_init(ios &, int = 0); ~Iostream_init(); Iostream_init &operator=(const Iostream_init &);
};
