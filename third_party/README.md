# third_party

Code we didn't write goes here. None of it counts as one of our data structures.

Right now it's just `httplib.h` from [cpp-httplib](https://github.com/yhirose/cpp-httplib) (MIT licence). It's what lets our C++ program act as a web server and answer requests from the browser.

It isn't in the repo yet (P0-1). To get it, download it into this folder:

```bash
curl -L -o third_party/httplib.h https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h
```

Or open that link in a browser and save the page as `httplib.h` here. Then commit it, so we're both on the same version.
