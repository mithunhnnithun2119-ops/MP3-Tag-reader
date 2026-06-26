<div align="center">

<img width="100%" src="https://capsule-render.vercel.app/api?type=waving&color=0:1a0533,50:3b0764,100:1e1b4b&height=220&section=header&text=🎵%20MP3%20Tag%20Reader&fontSize=60&fontColor=ffffff&fontAlignY=40&desc=A%20Command-Line%20ID3%20Metadata%20Editor%20in%20C&descAlignY=62&descSize=18&descColor=c084fc&animation=fadeIn"/>

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=700&size=19&duration=2500&pause=900&color=C084FC&center=true&vCenter=true&width=650&lines=🎼+View+%26+Edit+ID3+Metadata+Tags;🎵+Title+%7C+Artist+%7C+Album+%7C+Year;⚙️+Bitwise+File+Parsing+in+Pure+C;📁+Full+Command-Line+Interface;🔍+Validates+.mp3+Extension+Before+Processing" alt="Typing SVG" />

<br/>

![Language](https://img.shields.io/badge/Language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Unix-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![Standard](https://img.shields.io/badge/Standard-C99-blue?style=for-the-badge&logo=gnu&logoColor=white)
![Build](https://img.shields.io/badge/Build-GCC-orange?style=for-the-badge&logo=gnu&logoColor=white)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-c084fc?style=for-the-badge)

</div>

---

## 📌 Overview

**MP3 Tag Reader & Editor** is a lightweight, zero-dependency **command-line tool** written in **C** that reads and modifies **ID3v2 metadata tags** embedded inside `.mp3` files.

It lets you view and edit fields like **Title**, **Artist**, **Album**, and **Year** — directly from your terminal — without any GUI, third-party libraries, or internet connection.

Built entirely using **file I/O**, **bitwise operations**, **structs**, and **enums**, this project demonstrates deep understanding of binary file parsing and systems-level C programming.

---

## ✨ Features

| Feature | Description |
|--------|-------------|
| 📖 **View Tags** | Display all ID3 metadata from any `.mp3` file |
| ✏️ **Edit Tags** | Modify Title, Artist, Album, or Year from the CLI |
| ✅ **File Validation** | Rejects non-`.mp3` files before any processing |
| 🔢 **Bitwise Parsing** | Reads ID3 frame headers using bit-level operations |
| 🧱 **Struct + Enum Design** | Clean, organized frame data management |
| 🖥️ **CLI Driven** | All operations via command-line arguments |
| ❓ **Help Menu** | Built-in `--help` flag for usage guidance |

---

## 📁 Project Structure

```
📁 mp3-tag-reader/
│
├── 📄 main.c              → Entry point, argument parsing, operation dispatch
├── 📄 mp3.c               → Core tag read/write logic
├── 📄 mp3.h               → Struct, enum definitions & function declarations
├── 📄 id3.c               → ID3 frame parsing and bitwise operations
├── 📄 id3.h               → ID3 header/frame constants and declarations
├── 📄 utils.c             → Validation helpers (extension check, arg check)
├── 📄 utils.h             → Utility declarations
├── 📄 Makefile            → Build automation
└── 📄 README.md           → You are here
```

---

## 🚀 Getting Started

### Prerequisites

```bash
# Verify GCC is installed
gcc --version

# Install on Ubuntu/Debian
sudo apt install gcc build-essential

# Install on Fedora/RHEL
sudo dnf install gcc make
```

### Build

```bash
# Clone the repository
git clone https://github.com/mithunhnnithun2119-ops/mp3-tag-reader.git
cd mp3-tag-reader

# Build with Makefile
make

# Or manually compile
gcc main.c mp3.c id3.c utils.c -o mp3_tag_reader
```

---

## 🖥️ Usage

### Syntax

```bash
./mp3_tag_reader [OPTION] <file.mp3> [NEW_VALUE]
```

### Options

| Option | Description | Example |
|--------|-------------|---------|
| `-v` | View all tags | `./mp3_tag_reader -v song.mp3` |
| `-e title` | Edit the title tag | `./mp3_tag_reader -e title song.mp3 "New Title"` |
| `-e artist` | Edit the artist tag | `./mp3_tag_reader -e artist song.mp3 "Mithun"` |
| `-e album` | Edit the album tag | `./mp3_tag_reader -e album song.mp3 "My Album"` |
| `-e year` | Edit the year tag | `./mp3_tag_reader -e year song.mp3 "2024"` |
| `--help` | Show usage guide | `./mp3_tag_reader --help` |

---

## 🎬 Demo

### Viewing Tags

```bash
$ ./mp3_tag_reader -v song.mp3

┌─────────────────────────────────────────┐
│         🎵  MP3 Tag Reader v1.0         │
├──────────────┬──────────────────────────┤
│  Field       │  Value                   │
├──────────────┼──────────────────────────┤
│  Title       │  Believer                │
│  Artist      │  Imagine Dragons         │
│  Album       │  Evolve                  │
│  Year        │  2017                    │
│  Genre       │  Alternative Rock        │
└──────────────┴──────────────────────────┘
```

### Editing a Tag

```bash
$ ./mp3_tag_reader -e artist song.mp3 "Mithun H N"

✅ Artist updated successfully → "Mithun H N"
```

### Invalid File Handling

```bash
$ ./mp3_tag_reader -v document.pdf

❌ Error: Invalid file type. Only .mp3 files are supported.
```

### Help Menu

```bash
$ ./mp3_tag_reader --help

Usage: ./mp3_tag_reader [OPTION] <file.mp3> [VALUE]

Options:
  -v              View all ID3 tags of the mp3 file
  -e title        Edit the title tag
  -e artist       Edit the artist tag
  -e album        Edit the album tag
  -e year         Edit the year tag
  --help          Show this help message

Examples:
  ./mp3_tag_reader -v song.mp3
  ./mp3_tag_reader -e title song.mp3 "My Song"
```

---

## 🧠 Technical Deep Dive

### ID3v2 Tag Structure

An MP3 file begins with an **ID3v2 header** that stores metadata before the audio frames:

```
┌──────────────────────────────────────────────────┐
│              ID3v2 TAG LAYOUT                    │
├────────────┬─────────────────────────────────────┤
│  Bytes     │  Content                            │
├────────────┼─────────────────────────────────────┤
│  0–2       │  "ID3" identifier                   │
│  3         │  Version (e.g., 0x03 = ID3v2.3)     │
│  4         │  Revision                           │
│  5         │  Flags                              │
│  6–9       │  Tag size (syncsafe integer)        │
├────────────┼─────────────────────────────────────┤
│            │  FRAME 1 (e.g., TIT2 = Title)       │
│  0–3       │    Frame ID (4 ASCII chars)         │
│  4–7       │    Frame size (4 bytes)             │
│  8–9       │    Frame flags (2 bytes)            │
│  10+       │    Frame data (text content)        │
└────────────┴─────────────────────────────────────┘
```

### Syncsafe Integer Decoding

ID3v2 encodes the tag size as a **syncsafe integer** — each byte uses only 7 bits:

```c
/* Decode a 4-byte syncsafe integer */
uint32_t decode_syncsafe(unsigned char *buf) {
    return ((buf[0] & 0x7F) << 21) |
           ((buf[1] & 0x7F) << 14) |
           ((buf[2] & 0x7F) <<  7) |
           ((buf[3] & 0x7F));
}
```

### Data Structures

```c
/* Enum for supported ID3 frame types */
typedef enum {
    TITLE  = 0,   /* TIT2 */
    ARTIST = 1,   /* TPE1 */
    ALBUM  = 2,   /* TALB */
    YEAR   = 3    /* TYER */
} FrameType;

/* Struct to hold a single ID3 frame */
typedef struct {
    char      frame_id[5];    /* e.g., "TIT2\0" */
    uint32_t  size;           /* Frame content size in bytes */
    char      data[256];      /* Actual tag value */
} ID3Frame;

/* Struct for all tag data of one MP3 file */
typedef struct {
    ID3Frame title;
    ID3Frame artist;
    ID3Frame album;
    ID3Frame year;
} MP3Tags;
```

### File Extension Validation

```c
/* Validate that the input file has a .mp3 extension */
int is_valid_mp3(const char *filename) {
    const char *ext = strrchr(filename, '.');
    if (!ext) return 0;
    return (strcasecmp(ext, ".mp3") == 0);
}
```

---

## ⚙️ Key Concepts Applied

| Concept | Application in Project |
|--------|------------------------|
| `Bitwise Operations` | Syncsafe integer decoding, flag parsing |
| `File I/O` (`fread`, `fseek`, `fwrite`) | Binary read/write of ID3 frames |
| `Structs` | ID3Frame and MP3Tags data models |
| `Enums` | FrameType — clean mapping of tag names |
| `Pointers` | Struct access, string manipulation, file ops |
| `String Functions` | Extension validation, frame ID matching |
| `Command-line Arguments` | `argc`/`argv` for all user input |
| `Modular Programming` | Separated id3, mp3, utils, main modules |

---

## 🧪 Challenges & Solutions

```
❌ Challenge 1: Reading and updating ID3 frame data correctly
✅ Solution   : Carefully parsed frame headers byte-by-byte using
                fread() with precise offsets and sizes per the
                ID3v2 specification, then rewrote updated frames
                back to the exact file position using fseek().

❌ Challenge 2: File validation for .mp3 extension
✅ Solution   : Used strrchr() to locate the last '.' in the
                filename and strcasecmp() for case-insensitive
                extension comparison before any file operation.

❌ Challenge 3: Syncsafe integer decoding for tag size
✅ Solution   : Implemented a 4-byte bitwise decode function
                masking each byte with 0x7F and left-shifting
                by 7-bit increments per the ID3v2 standard.

❌ Challenge 4: Supporting multiple edit flags in one command
✅ Solution   : Used a flag-based argument parser with strcmp()
                to map CLI options to FrameType enum values,
                then dispatched to the correct write function.
```

---

## 📈 Future Enhancements

- [ ] 🖼️ Support album art (APIC frame) extraction and embedding
- [ ] 🎚️ Add ID3v1 tag support for legacy MP3 files
- [ ] 📂 Batch tag editing for entire directories
- [ ] 📤 Export tags to `.csv` or `.json` format
- [ ] 🎨 Colored terminal output using ANSI escape codes
- [ ] 🔢 Support track number and genre (TRCK, TCON frames)

---

## 🎓 Learning Outcomes

By building this project, I gained hands-on experience in:

- **Binary file parsing** — working below the text layer with raw bytes
- **ID3v2 specification** — understanding a real-world binary format standard
- **Bitwise programming** — using masks and shifts for syncsafe decoding
- **Modular C design** — clean separation of concerns across multiple files
- **CLI argument handling** — robust multi-flag command-line interfaces
- **Input validation** — defensive programming before any file I/O

---

## 👤 Author

<div align="center">

| Field | Details |
|-------|---------|
| **Name** | Mithun H N |
| **Degree** | B.E. ECE — Visvesvaraya Technological University (CGPA: 8.13) |
| **Training** | Advanced Embedded Systems — Emertxe, Bangalore |
| **Certification** | Skill India / NSDC — ELE/Q1501 (Embedded Software Engineer) |
| **LinkedIn** | [linkedin.com/in/mithun-hn](https://www.linkedin.com/in/mithun-hn) |
| **GitHub** | [github.com/mithunhnnithun2119-ops](https://github.com/mithunhnnithun2119-ops) |
| **Email** | mithunhnmithun2119@gmail.com |

</div>

---

## 📜 License

```
MIT License

Copyright (c) 2024 Mithun H N

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files, to deal in the Software
without restriction — including the rights to use, copy, modify, merge,
publish, distribute, sublicense, and/or sell copies of the Software.
```

---

<div align="center">

<img width="100%" src="https://capsule-render.vercel.app/api?type=waving&color=0:1e1b4b,50:3b0764,100:1a0533&height=120&section=footer&animation=fadeIn"/>

*"Audio is just bytes — and bytes are just bits — and bits, I understand."* — Mithun H N

![Visitor Count](https://komarev.com/ghpvc/?username=mithunhnnithun2119-ops&color=c084fc&style=for-the-badge&label=PROFILE+VIEWS)

⭐ **If this project helped you, please give it a star!** ⭐

</div>
