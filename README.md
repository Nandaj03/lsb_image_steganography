# 🔐 LSB Image Steganography

A C-based implementation of **Least Significant Bit (LSB) Steganography** that allows you to secretly embed any file inside a BMP image — without any visible change to the image.

---

## 📌 What is LSB Steganography?

Steganography is the art of hiding information in plain sight. The **LSB technique** works by replacing the least significant bit of each pixel's color channel with bits from a secret payload. Since the human eye cannot detect such subtle changes, the output image looks identical to the original.

```
Original pixel byte:  1 1 0 1 0 1 1 [0]
Secret data bit:                     [1]
Stego pixel byte:     1 1 0 1 0 1 1 [1]  ← visually identical
```

---

## 📁 Project Structure

```
lsb_image_steganography/
├── main.c          # Entry point — handles encode/decode mode selection
├── encode.c        # Encoding logic — embeds secret file into BMP
├── encode.h        # Encoder function declarations
├── decode.c        # Decoding logic — extracts secret file from stego image
├── decode.h        # Decoder function declarations
├── common.h        # Shared constants and utility declarations
├── types.h         # Custom type definitions
├── makefile        # Build configuration
├── image.bmp       # Sample input BMP image
├── beautiful.bmp   # Sample BMP image
├── stego.bmp       # Output stego image (generated after encoding)
├── secret.txt      # Sample secret text file
├── secret.csv      # Sample secret CSV file
└── demo.txt        # Demo input file
```

---

## ⚙️ How It Works

### Encoding
1. Reads the source BMP image pixel by pixel
2. Reads the secret file byte by byte
3. Embeds each bit of the secret data into the LSB of each pixel channel
4. Writes the resulting stego BMP image — visually identical to the original

### Decoding
1. Reads the stego BMP image
2. Extracts the LSB from each pixel channel
3. Reconstructs the original secret file from the extracted bits
4. Saves the output to a specified file

---

## 🛠️ Build Instructions

### Prerequisites
- GCC compiler
- Linux / Unix environment (or Windows with MinGW)
- A BMP image file as the cover image

### Compile

```bash
make
```

Or manually:

```bash
gcc main.c encode.c decode.c -o stego
```

---

## 🚀 Usage

### Encode (Hide a secret file inside an image)

```bash
./stego -e <source_image.bmp> <secret_file> <output_image.bmp>
```

**Example:**
```bash
./stego -e image.bmp secret.txt stego.bmp
```

### Decode (Extract the hidden file from a stego image)

```bash
./stego -d <stego_image.bmp> <output_file>
```

**Example:**
```bash
./stego -d stego.bmp extracted_secret.txt
```

---

## 📊 Supported File Types

| Cover Image | Secret Payload |
|-------------|----------------|
| `.bmp`      | `.txt`         |
| `.bmp`      | `.csv`         |
| `.bmp`      | Any binary file |

> **Note:** The cover BMP image must be large enough to hold the secret file. As a rule of thumb, 1 pixel can store 3 bits (one per RGB channel), so the image must have at least `(secret_file_size_in_bytes × 8) / 3` pixels.

---

## 🧠 Key Concepts

- **Bit manipulation in C** — direct operation on individual bits using bitwise operators
- **BMP file format parsing** — reading and writing raw pixel data while preserving headers
- **Steganographic capacity** — understanding limits of data hidden per image
- **Modular design** — clean separation of encode, decode, and shared logic

---

## 📷 Example

| Original Image | Stego Image (with hidden data) |
|:-:|:-:|
| Visually identical | Visually identical |

*The two images look the same — but the stego image contains a hidden secret file embedded in its pixel data.*

---

## 🔒 Limitations

- Only supports **BMP** format (uncompressed) as the cover image
- The secret file size is limited by the image's pixel capacity
- Does not include encryption — for stronger security, encrypt the payload before embedding

---

## 📚 References

- [Steganography – Wikipedia](https://en.wikipedia.org/wiki/Steganography)
- [LSB Steganography Explained](https://en.wikipedia.org/wiki/Steganography#Digital_messages)
- [BMP File Format](https://en.wikipedia.org/wiki/BMP_file_format)

---

## 👤 Author

**Nandaj03**  
🔗 GitHub: [https://github.com/Nandaj03](https://github.com/Nandaj03)

---

