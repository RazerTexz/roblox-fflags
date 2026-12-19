ifeq ($(OS),Windows_NT)
    HOST := windows-x86_64
else ifeq ($(shell uname -s),Darwin)
    HOST := darwin-x86_64
else ifeq ($(shell uname -s),Linux)
    ifeq ($(shell uname -m),aarch64)
        HOST := linux-arm64
    else
        HOST := linux-x86_64
    endif
endif

CLANG := $(ANDROID_NDK_LATEST_HOME)/toolchains/llvm/prebuilt/$(HOST)/bin/aarch64-linux-android21-clang 

librobloxfflags.so: main.o
	$(CLANG) -shared -s -o $@ $^

%.o: src/%.c
	$(CLANG) -c -std=c23 -O2 -fPIC -o $@ $<
