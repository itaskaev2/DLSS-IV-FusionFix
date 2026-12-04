# Building DLSS-IV for FusionFix

```
.\tools\fetch-ngx.ps1
.\tools\fetch-xess.ps1 -Runtime
.\tools\fetch-runtime.ps1
.\build.ps1 -Release
.\build-host.ps1 -Release
.\package.ps1
```

`dist\` then holds the zip and `SHA256SUMS.txt`. You need the build tools listed below. `.github/workflows/build.yml`
runs the same steps for every release.

The original author's build notes, with the details of every script, are in [ORIGINAL-README.md](ORIGINAL-README.md).
