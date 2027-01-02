# The program the natural voice runs in: llama.cpp's llama-server (MIT), for the graphics card (Vulkan) and the
# processor. Goes next to the app, in voice-engine; the model itself is an extra. Pinned to one build by its hash.
#   pwsh tools/voice-engine.ps1 -Destination dist\bin
param([Parameter(Mandatory)][string]$Destination, [string]$Zip = "")
$ErrorActionPreference = "Stop"
$build = "b13895"
$name = "llama-$build-bin-win-vulkan-x64.zip"
$sha = "6ac73346eb5f5f1b561ea5e15e33f1db6199ea00d85c093d8ba399024a752c40"
$work = Join-Path ([IO.Path]::GetTempPath()) "voice-engine-$([guid]::NewGuid().ToString('N'))"
New-Item -ItemType Directory -Path $work | Out-Null
if (-not $Zip) {
    $Zip = Join-Path $work $name
    Invoke-WebRequest "https://github.com/ggml-org/llama.cpp/releases/download/$build/$name" -OutFile $Zip -MaximumRetryCount 5 -RetryIntervalSec 10
}
if ((Get-FileHash $Zip -Algorithm SHA256).Hash -ne $sha) { throw "voice engine: the download is not the build it should be" }
Expand-Archive $Zip (Join-Path $work "all")
$out = Join-Path $Destination "voice-engine"
New-Item -ItemType Directory -Force -Path $out | Out-Null
$files = "llama-server.exe", "llama-server-impl.dll", "llama-common.dll", "llama.dll", "mtmd.dll", "ggml.dll", "ggml-base.dll",
         "ggml-vulkan.dll", "ggml-cpu-*.dll", "libomp.dll", "LICENSE-LLVM-OpenMP"
foreach ($f in $files) {
    $found = Get-ChildItem (Join-Path $work "all") -Recurse -Filter $f
    if (-not $found) { throw "voice engine: $f is missing from $name" }
    $found | Copy-Item -Destination $out -Force
}
@"
llama.cpp $build (https://github.com/ggml-org/llama.cpp)

MIT License

Copyright (c) 2023-2026 The ggml authors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
"@ | Set-Content (Join-Path $out "LICENSE-llama.cpp")
Remove-Item $work -Recurse -Force
& (Join-Path $out "llama-server.exe") --version
if ($LASTEXITCODE -ne 0) { throw "voice engine: it does not start" }
