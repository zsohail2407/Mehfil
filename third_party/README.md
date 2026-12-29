# third_party

Code we didn't write goes here. None of it counts as one of our data structures.

## httplib.h

From [cpp-httplib](https://github.com/yhirose/cpp-httplib) (MIT licence). It's what lets our C++ program act as a web server and answer requests from the browser. With OpenSSL, it's also how the server calls the Google APIs.

It isn't in the repo yet (P0-1). To get it, download it into this folder:

```bash
curl -L -o third_party/httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h
```

Or open that link in a browser and save the page as `httplib.h` here. Then commit it, so we're both on the same version.

## json.hpp

From [nlohmann/json](https://github.com/nlohmann/json) (MIT licence). We only use it to read the JSON that comes back from Google in src/google/GoogleClient. Our own replies to the browser are written by src/utils/Json, so this doesn't replace any of our code.

Download it into this folder the same way as httplib.h (P0-1):

```bash
curl -L -o third_party/json.hpp https://github.com/nlohmann/json/releases/latest/download/json.hpp
```

Then commit it.

## OpenSSL

Google only accepts HTTPS, so cpp-httplib needs OpenSSL. We also use its SHA-256 function for hashing passwords. It doesn't go in this folder. Each of us installs it on our own laptop (P0-6).

The easiest way on Windows is the "Win64 OpenSSL" installer from slproweb.com. Get the full version, not "Light", because Light doesn't include the files needed for compiling. It installs to `C:\Program Files\OpenSSL-Win64` by default, which is where `CMakeLists.txt` and `build.bat` look for it. If you put it somewhere else, see the comments in those two files.

It takes roughly half a gigabyte of space.

That installer is made for Visual Studio. If you build with g++ (MinGW) instead, its library files might not link. In that case, the easier route is MSYS2, where `pacman -S mingw-w64-x86_64-openssl` installs a MinGW version of OpenSSL, and then you set `OPENSSL_DIR` in build.bat to `C:\msys64\mingw64`.
