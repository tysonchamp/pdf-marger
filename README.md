# PDF Merger Utility

A fast, lightweight, and cross-platform command-line utility for merging multiple PDF files into a single document. Built with C++ and the Apache-licensed [QPDF](https://github.com/qpdf/qpdf) library, it is designed specifically for safe, high-performance integration into web applications like Laravel, Node.js, and Python backends.

## Table of Contents
- [Prerequisites](#prerequisites)
- [Installation and Building](#installation-and-building)
  - [Ubuntu / Debian Linux](#ubuntu--debian-linux)
  - [macOS](#macos)
  - [Windows](#windows)
- [Command Line Usage](#command-line-usage)
- [Web Application Integration](#web-application-integration)
  - [PHP / Laravel](#php--laravel)
  - [Node.js / Express](#nodejs--express)
  - [Python / Django / FastAPI](#python--django--fastapi)
- [Security Best Practices](#security-best-practices)

## Prerequisites

Before building the tool, you will need:
1. **C++ Compiler**: `g++`, `clang++`, or MSVC (supports C++11 or higher).
2. **CMake**: Build system (version 3.10+).
3. **QPDF Library**: The C++ library used for safe PDF parsing and merging.

---

## Installation and Building

### Ubuntu / Debian Linux

For production web servers or local Linux development:

1. Install the required build tools and the QPDF development headers:
   ```bash
   sudo apt update
   sudo apt install build-essential cmake pkg-config libqpdf-dev
   ```

2. Build the binary:
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```
   The compiled executable will be located in the `build` directory as `pdf_merger`.

### macOS

Using [Homebrew](https://brew.sh/):

1. Install CMake and QPDF:
   ```bash
   brew install cmake qpdf
   ```

2. Build the binary:
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

### Windows

The easiest way to build on Windows is using [vcpkg](https://vcpkg.io/) and Visual Studio:

1. Install QPDF via vcpkg:
   ```cmd
   vcpkg install qpdf:x64-windows
   ```

2. Build using CMake, pointing to your vcpkg toolchain:
   ```cmd
   mkdir build && cd build
   cmake .. -DCMAKE_TOOLCHAIN_FILE="C:/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake"
   cmake --build . --config Release
   ```
   The compiled `.exe` will be found in the `build/Release` folder.

---

## Command Line Usage

Once compiled, you can test the binary directly from your terminal. 
The syntax is simple: the *first* argument is the output file path, and all subsequent arguments are the input files to merge.

```bash
./pdf_merger path/to/output.pdf path/to/input1.pdf path/to/input2.pdf [input3.pdf ...]
```

---

## Web Application Integration

This utility is designed to be invoked as a subprocess from your web application backend. **Never use `shell_exec` or backticks directly with user input**, as this can lead to command injection. Always use your language's secure process/spawn libraries.

### PHP / Laravel

In Laravel (or any modern PHP application), use the **Symfony Process** component. This handles argument escaping automatically.

```php
<?php

namespace App\Services;

use Symfony\Component\Process\Process;
use Symfony\Component\Process\Exception\ProcessFailedException;

class PdfService
{
    public function mergePdfs(string $outputPath, array $inputPaths): bool
    {
        // 1. Define the path to your compiled binary
        // Note: Make sure the web server (e.g., www-data) has execute permissions for this file
        $binaryPath = base_path('bin/pdf_merger'); 
        
        // 2. Build the command array: [binary, output, input1, input2...]
        $command = array_merge([$binaryPath, $outputPath], $inputPaths);

        // 3. Execute securely
        $process = new Process($command);
        $process->run();

        // 4. Handle errors
        if (!$process->isSuccessful()) {
            throw new ProcessFailedException($process);
        }

        return true;
    }
}
```

### Node.js / Express

Use the built-in `child_process.spawn` method (avoid `exec`).

```javascript
const { spawn } = require('child_process');

function mergePdfs(outputPath, inputPaths) {
    return new Promise((resolve, reject) => {
        const binaryPath = './bin/pdf_merger';
        
        // The arguments array: [output, input1, input2...]
        const args = [outputPath, ...inputPaths];
        
        const process = spawn(binaryPath, args);

        process.on('close', (code) => {
            if (code === 0) {
                resolve('PDFs merged successfully');
            } else {
                reject(new Error(`PDF merger failed with exit code ${code}`));
            }
        });
        
        // Optional: Capture error output for debugging
        process.stderr.on('data', (data) => {
            console.error(`Merger Error: ${data}`);
        });
    });
}
```

### Python / Django / FastAPI

Use the built-in `subprocess.run` method.

```python
import subprocess

def merge_pdfs(output_path: str, input_paths: list[str]):
    binary_path = './bin/pdf_merger'
    
    # Command list: [binary, output, input1, input2...]
    command = [binary_path, output_path] + input_paths
    
    try:
        # run() with a list automatically escapes arguments
        result = subprocess.run(
            command, 
            check=True, 
            capture_output=True, 
            text=True
        )
        return True
    except subprocess.CalledProcessError as e:
        print(f"Failed to merge PDFs. Error: {e.stderr}")
        return False
```

---

## Security Best Practices

1. **File Path Validation**: Always ensure the input paths provided by users actually exist and that they only point to files within your application's allowed storage directories (e.g., Laravel's `storage/app` folder) to prevent Directory Traversal attacks.
2. **Execution Permissions**: Ensure the `pdf_merger` binary has the execution bit set (`chmod +x pdf_merger`) and is readable by your web server's user (`www-data`, `nginx`, etc.).
3. **Avoid Shell Execution**: Always pass arguments as an array to your process spawner (like `Symfony\Process` or Python's `subprocess`). Never pass a raw, concatenated string to a shell executor.
