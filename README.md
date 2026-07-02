# Huffman File Compressor

A command-line file compression tool built in C++ using the Huffman coding algorithm.
Compresses any text file losslessly and decompresses it back to the exact original.

---

## What is Huffman Coding?

Huffman coding is a **greedy algorithm** that assigns shorter binary codes to characters
that appear more frequently, and longer codes to characters that appear rarely.

For example, in the word `MISSISSIPPI`:
- `I` appears 4 times → gets a short code like `0`
- `S` appears 4 times → gets a short code like `11`
- `M` appears 1 time  → gets a longer code like `100`

This way, the most common characters take fewer bits — saving space overall.

---

## DSA Concepts Used

| Concept | Where it's used |
|---|---|
| **Min-Heap (Priority Queue)** | Always extract two lowest frequency nodes to build the tree |
| **Binary Tree** | Stores the Huffman encoding structure (left = 0, right = 1) |
| **Hash Map** | O(1) character frequency lookup and code lookup during encoding |
| **Recursion** | Traverse the tree to generate binary codes for each character |
| **Bit Manipulation** | Pack 8 bits into 1 byte for actual binary compression |
| **Greedy Algorithm** | Always combine the two smallest nodes — guarantees optimal encoding |

---

## C++ Concepts Used

- File I/O (`ifstream`, `ofstream`) with binary mode
- `priority_queue` with custom comparator (min-heap)
- `unordered_map` and `map` for frequency and code storage
- Structs with constructors
- Pointers and dynamic memory (`new`, `delete`)
- Bit manipulation operators (`|=`, `<<`, `&`)
- Recursion

---

## Project Structure

```
HuffmanCompressor/
├── huffman.cpp        # Core algorithm + main entry point
├── fileHandler.cpp    # File validation and utility functions
├── test.txt           # Sample input file
└── README.md          # This file
```

### What each file does

**huffman.cpp**
Contains the entire compression logic:
- `buildHuffmanTree()` — builds optimal binary tree using a min-heap
- `generateCodes()` — recursively walks tree and assigns binary codes
- `compress()` — reads file, builds tree, encodes, writes `.huff` file
- `decompress()` — reads `.huff` file, rebuilds tree, decodes back to original
- `getCompressionRatio()` — compares file sizes and returns % reduction
- `main()` — handles command-line arguments and calls the right function

**fileHandler.cpp**
Contains file utility functions used in `main()` before any compression happens:
- `fileExists()` — checks if a file is on disk
- `getFileSize()` — returns file size in bytes
- `isFileEmpty()` — returns true if file has 0 bytes
- `getFileExtension()` — extracts `.txt`, `.huff` etc from filename
- `validateInputFile()` — runs all checks before compressing
- `validateOutputFile()` — checks output path is writable
- `printFileInfo()` — prints filename, size, extension to terminal

---

## How it Works (Step by Step)

### Compression
```
1. Read the input file
2. Count how many times each character appears (frequency table)
3. Create a leaf node for each character in a min-heap
4. Repeatedly combine two lowest-frequency nodes into a parent node
5. Repeat until one node remains → this is the root of the Huffman tree
6. Walk the tree recursively to generate binary codes for each character
7. Replace every character in the file with its binary code
8. Pack every 8 bits into 1 real byte
9. Write frequency table + padding info + compressed bytes to .huff file
```

### Decompression
```
1. Read the frequency table from the .huff file
2. Rebuild the exact same Huffman tree from those frequencies
3. Read the compressed bytes and convert back to a bit string
4. Remove padding bits from the end
5. Walk the tree bit by bit (0 = go left, 1 = go right)
6. When a leaf node is reached, record that character and return to root
7. Repeat until all bits are decoded
8. Write decoded text to output file
```

---

## Time and Space Complexity

| Operation | Time Complexity | Space Complexity |
|---|---|---|
| Count frequencies | O(m) | O(n) |
| Build Huffman tree | O(n log n) | O(n) |
| Generate codes | O(n) | O(n) |
| Encode file | O(m) | O(m) |
| Decode file | O(m) | O(n) |

Where:
- **n** = number of unique characters (max 256)
- **m** = total file size in bytes

---

## How to Build and Run

### Requirements
- C++17 or later
- g++ compiler

### Compile
```bash
g++ -std=c++17 huffman.cpp -o huffman_compressor
```

### Compress a file
```bash
./huffman_compressor compress input.txt output.huff
```

### Decompress a file
```bash
./huffman_compressor decompress output.huff restored.txt
```

### Verify the decompressed file matches original
```bash
diff input.txt restored.txt
```
No output = files are identical = lossless compression confirmed.

---

## Sample Output

```
Input file:
------------------------------
File name  : bigtest.txt
Extension  : .txt
Size       : 9800 bytes (9.57 KB)
------------------------------
Output file:
------------------------------
File name  : bigtest.huff
Extension  : .huff
Size       : 5500 bytes (5.37 KB)
------------------------------
Compression successful!
Compression ratio: 43.87%
```

---

## Compression Performance

| File Type | File Size | Compressed Size | Ratio |
|---|---|---|---|
| Repetitive text | 15,800 bytes | 8,873 bytes | 43.8% |
| Random short text | 52 bytes | 173 bytes | -232% |

> **Note:** Huffman coding has a fixed overhead from storing the frequency table.
> For very small files (under ~200 bytes), the overhead is larger than the savings,
> so the compressed file may end up bigger. This is expected behaviour — the same
> thing happens in gzip and WinZip on tiny files.

---

## Edge Cases Handled

- **Single unique character** — entire file is `AAAAAAA` — tree has one node, code forced to `"0"`
- **Empty file** — rejected early with a clear error message
- **File not found** — rejected with clear error before any processing starts
- **Output file already exists** — warns the user before overwriting
- **Binary files** — reads and writes in binary mode, works on any file type

---

## What I Learned

- How greedy algorithms produce optimal solutions (Huffman is provably optimal for prefix-free codes)
- Why `map` must be used instead of `unordered_map` for frequency storage — deterministic iteration order is required so the same tree is rebuilt during decompression
- How bit manipulation works at the byte level to actually save disk space
- The difference between "compression in memory" (bit string) vs "compression on disk" (packed bytes)
- Real tools like gzip fail on tiny files for the same overhead reason

---

## Author

Poojitha
B.Tech — IIIT Kottayam