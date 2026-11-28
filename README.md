# 🔐 Image Steganography Using C

A **C-based Image Steganography project** that hides secret text messages inside BMP images using the Least Significant Bit (LSB) technique and retrieves the hidden message through decoding.

## 📌 Project Overview

Steganography is the technique of hiding information inside another file so that the existence of the secret message is not easily noticeable.

This project implements image steganography using the **Least Significant Bit (LSB)** technique. It encodes a secret text file into a BMP image by modifying selected pixel bits and decodes the hidden message from the generated stego image.

The application supports both encoding and decoding through command-line arguments.

## ✨ Features

- **Encoding:** Hides a secret text file inside a BMP image.
- **Decoding:** Extracts the hidden message from a stego image.
- **LSB Technique:** Uses Least Significant Bit manipulation to embed secret data.
- **File Validation:** Validates input files and their extensions.
- **Capacity Validation:** Checks whether the source image can accommodate the secret message.
- **Custom Output:** Supports optional output filenames for encoding and decoding.
- **Command-Line Interface:** Provides separate options for encoding (`-e`) and decoding (`-d`).

## 🛠️ Technologies & Concepts

![C](https://img.shields.io/badge/Language-C-blue?style=flat-square&logo=c)
![Platform](https://img.shields.io/badge/Platform-Linux-orange?style=flat-square&logo=linux)

- C Programming
- File Handling
- Bitwise Operations
- Bit Manipulation
- LSB Steganography
- Command-Line Arguments
- Modular Programming

## 📁 Project Structure

```text
Steganography/
│
├── main.c
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── common.h
├── types.h
│
├── .gitignore
└── README.md
```

## ⚙️ Compilation

Clone the repository:

```bash
git clone https://github.com/navyaprakash-bit/Steganography.git
cd Steganography
```

Compile the source files:

```bash
gcc -Wall -Wextra main.c encode.c decode.c -o lsb_steg
```

## ▶️ Execution

### Encoding

```bash
./lsb_steg -e <input.bmp> <secret.txt> [output.bmp]
```

Example:

```bash
./lsb_steg -e beautiful.bmp secret.txt steged_img.bmp
```

If no output filename is specified, the program creates `steged_img.bmp` by default.

### Decoding

```bash
./lsb_steg -d <stego_image.bmp> [output.txt]
```

Example:

```bash
./lsb_steg -d steged_img.bmp recovered.txt
```

If no output filename is specified, the decoder uses its default output filename.

## 🎯 Learning Outcomes

- Understanding the fundamentals of image steganography.
- Implementing LSB-based data hiding and extraction.
- Applying bitwise operations to manipulate image data.
- Working with BMP files and file I/O operations.
- Handling command-line arguments and input validation.
- Developing modular applications using C.

## 👩‍💻 Author

**Navya Prakash**

Electronics & Instrumentation Engineering  
Emertxe Embedded Systems Training

---

⭐ *A hands-on C programming project demonstrating data hiding and extraction using LSB image steganography.*
