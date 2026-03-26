# DLMS Wireshark Dissector

A Device Language Message Specification (DLMS) dissector plugin for Wireshark.

This plugin supports dissecting DLMS protocol from live captures or pcap files, including support for:
- TCP ports: 4059 (IANA), 4060-4069.
- Deciphering: Security Suite 0 (AES-128-GCM).
- Reassembly: HDLC and Data-With-Block.

![Screenshot](screenshot.png)

## Build and Install

### Prerequisites

You need the Wireshark and Gcrypt development libraries installed.

**On Debian/Ubuntu:**
```bash
sudo apt-get install wireshark-dev libgcrypt20-dev cmake g++
```

**On macOS (using Homebrew):**
```bash
brew install wireshark libgcrypt cmake
```

### Compilation

The project uses CMake for a professional and portable build process:

```bash
mkdir build
cd build
cmake ..
make
```

### Installation

To install the plugin to the system plugins directory (requires `sudo`):

```bash
sudo make install
```

**Tip for macOS users:** If you prefer to install to your **Personal Plugins** directory (no `sudo` required), you can specify it during the CMake configuration:

```bash
cmake -DPLUGIN_INSTALL_DIR="$HOME/Library/Application Support/Wireshark/plugins/$(wireshark --version | head -n 1 | awk '{print $2}' | cut -d. -f1-2)/epan" ..
make install
```

## Configuration

- **Ciphering:** Ciphering parameters (keys) can be modified in `include/dlms-keys.h`.
- **Ports:** The dissector automatically attaches to ports 4059-4069.

## License

This project is licensed under the GNU General Public License version 2, the same as Wireshark.

## References
1. IEC 62056-5-3 (DLMS Green Book)
2. IEC 62056-6-2 (DLMS Blue Book)
3. [Gurux DLMS C++ implementation](https://github.com/Gurux/Gurux.DLMS.cpp)
