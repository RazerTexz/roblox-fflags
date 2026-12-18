# Roblox FFlags

## Installation

1. Add to `lib/arm64-v8a/`: [librobloxfflags.so](https://github.com/RazerTexz/roblox-fflags/actions?query=branch%3Amain).
2. Add to `com/roblox/client/RobloxApplication.smali` -> `onCreate` after `.registers` or `.locals`:
```smali
    const-string v0, "robloxfflags"

    invoke-static {v0}, Ljava/lang/System;->loadLibrary(Ljava/lang/String;)V
```
