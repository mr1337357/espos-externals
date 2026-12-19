# ESP-OS Application Toolchain Companion

A companion project to the [ESP-OS kernel](https://github.com/mr1337357/ESP-OS) that provides scripts for creating an application toolchain, along with a minimal libc implementation and example programs.

## What is this?

This repository contains the essential building blocks for developing applications that run on ESP-OS (a Unix-like OS running on ESP32 series microcontrollers). It complements the core ESP-OS kernel by providing:

- **Application Toolchain Scripts**: Automated scripts to build cross-compilation toolchains specifically optimized for ESP-OS
- **Minimal libc Implementation**: A lightweight C standard library implementation suitable for resource-constrained embedded systems
- **Example Programs**: Sample applications demonstrating how to write and compile programs that integrate with ESP-OS

## Project Purpose

The primary goal of this project is to simplify the development process for creating application-level software that runs on top of ESP-OS. By providing pre-built toolchains and a minimal libc, it reduces the complexity typically associated with embedded C development on ESP32-based devices, while maintaining full compatibility with the ESP-OS kernel's Unix-like environment.
