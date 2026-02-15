# TinySPV-C: Minimalist Bitcoin SPV Node

A lightweight, zero-dependency implementation of a **Bitcoin Simplified Payment Verification (SPV) Node** written in raw C.

This project connects to the Bitcoin Mainnet, performs the P2P handshake, maintains a persistent connection via `ping`/`pong`, and synchronizes block headers starting from the Genesis Block.

## 🚀 Features

* **Raw TCP Networking:** Manually manages socket connections to Bitcoin nodes without high-level networking libraries.
* **Protocol Implementation:** Constructs and parses Bitcoin Wire Protocol messages (`version`, `verack`, `getheaders`, `headers`, `ping`, `pong`) byte-by-byte.
* **Chain Synchronization:** Download and validates block headers in batches of 2,000, verifying the cryptographic link between blocks (Parent Hash $\leftarrow$ Current Hash).
* **Endianness Handling:** Manually handles Little-Endian to Big-Endian conversions required by the Bitcoin protocol (e.g., for IP addresses and block hashes).

## 🛠️ Tech Stack

* **Language:** C (Standard C99)
* **Cryptography:** OpenSSL (`libssl-dev`) for double-SHA256 checksums.
* **Platform:** Linux (Ubuntu/Debian)

## 📦 Installation & Usage

### 1. Dependencies
Ensure you have the OpenSSL development libraries installed:

```bash
sudo apt-get update
sudo apt-get install libssl-dev