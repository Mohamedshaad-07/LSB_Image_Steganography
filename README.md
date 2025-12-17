# LSB Image Steganography using C

## 📌 Project Overview
This project implements **Image Steganography** using the **Least Significant Bit (LSB)** technique to securely hide secret text data inside a BMP image. The hidden data is embedded by modifying the least significant bits of image pixels, ensuring that there is no visible change in image quality.

The application supports both **encoding** (hiding data) and **decoding** (extracting data) operations using command-line arguments.

---

## 🔐 What is LSB Steganography?
LSB steganography is a data-hiding technique where the least significant bit of each pixel byte in an image is replaced with a bit of the secret message. Since changes occur at the bit level, the human eye cannot easily detect them.

---

## ⚙️ Features
- Encode secret text files into BMP images
- Decode hidden text from stego images
- Supports custom output image name
- Preserves original image quality
- Uses low-level **bitwise operations**
- Proper error handling and validation

---

## 🛠️ Technologies Used
- C Programming Language  
- File Handling (`fopen`, `fread`, `fwrite`)  
- Bitwise Operations  
- Structures and Pointers  
- Linux / GCC Compiler  

---

## 📂 Project Structure
├── encode.c
├── decode.c
├── main.c
├── encode.h
├── decode.h
├── common.h
├── types.h
├── sample.bmp
└── README.md

## ▶️ How to Compile
```bash
gcc *.c -o stego

How to Run
Encode
./stego -e source.bmp secret.txt stego.bmp

source.bmp → Original image

secret.txt → Text file to hide

stego.bmp → Output image (optional)

Decode
./stego -d stego.bmp

🔄 Encoding Process

1.Validate input arguments
2.Read BMP image header

3.Check image capacity

4.Encode magic string

5.Encode secret file extension

6.Encode secret file size

7.Encode secret file data

8.Copy remaining image data

🔍 Decoding Process

1.Validate input arguments

2.Read stego image

3.Decode magic string

4.Extract file extension

5.Decode secret file size

6.Extract secret file data

7.Save decoded output file

📸 Sample Output

Original Image → No visible changes

Stego Image → Visually identical

Decoded File → Matches original secret file

🎯 Learning Outcomes

Deep understanding of bitwise manipulation

Practical exposure to low-level file processing

Improved debugging and memory management skills

Insight into data security techniques

🚀 Future Enhancements

Support for other image formats (PNG, JPG)

Encrypt secret data before encoding

Add password protection

Improve performance for large files

👤 Author

Mohamed Shaad
Embedded Systems & Software Enthusiast
📧 Email: mohamedshaad892@gmail.com

🔗 LinkedIn: linkedin.com/in/mohamed-shaad-hit2004
💻 GitHub: github.com/Mohamedshaad-07
