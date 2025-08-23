# 🌐 C++ Mini Web Browser

A lightweight web browser built **entirely in C++**, without relying on high-level HTTP or browser libraries.  
This project was developed as a **learning journey (Day 1 → Day 10)** to understand how modern browsers work — from **networking (HTTP)** to **parsing HTML/CSS** and **rendering pages**.

---

## 📌 Features

- 🔌 **Networking**
  - Implemented low-level **TCP sockets** (Winsock on Windows, POSIX sockets on Linux/Mac).
  - Sends raw **HTTP GET** requests.
  - Handles multiple addresses returned by `getaddrinfo`.
  - Supports HTTP/1.1 responses.

- 📜 **HTTP Parsing**
  - Extracts **status line** (version, code, message).
  - Parses **headers** into key-value pairs.
  - Separates body for further processing.

- 🧩 **HTML Parsing (via Gumbo)**
  - Built a recursive parser using **Google’s Gumbo Parser**.
  - Extracts key HTML tags: `<h1>`, `<p>`, `<a>`, `<img>`, `<title>`.
  - Generates a simple **DOM tree** representation.

- 🎨 **CSS Parsing (basic)**
  - Parses inline and simple external CSS rules.
  - Supports basic styling: text color, bold, italics, headings.

- 🖼️ **Rendering**
  - Console-based rendering (for text layout).
  - Graphical window (using SDL2 or similar) to render text and images.
  - Simple **box model** layout engine.

- ⚡ **Performance**
  - Handles multiple responses.
  - Can parse and display small real-world sites (e.g., `example.com`, `info.cern.ch`).

---


## 🔧 Tech Stack

- Language: C++17

- Build System: CMake

- Libraries:

- Winsock2 / POSIX sockets (Networking)

- Gumbo Parser
  (HTML parsing)

- Custom CSS parser (written from scratch)

- SDL2 (for rendering, optional)

## 🛠️ Build Instructions
1. Clone the repository
```bash   
git clone https://github.com/TanmayTiwarii/multithreaded_browser.git
cd multithreaded_browser
```
3. Install Gumbo Parser
```
git clone https://github.com/Sigil-Ebook/sigil-gumbo.git
cd sigil-gumbo
mkdir build && cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

Copy the generated libgumbo.dll (Windows) or .so/.a (Linux/Mac) into your project’s libs/ directory.

4. Build the project
```
mkdir build && cd build
cmake ..
cmake --build .
```
5. Run
```
./browser.exe http://example.com
```
## 📅 Roadmap / Development Journey

- Day 1–2: Networking (sockets, HTTP GET, raw response).

- Day 3–4: HTTP response parsing (status, headers, body).

- Day 5–6: Integrated Gumbo parser → extracted DOM tree.

- Day 7–8: Built basic CSS parser → applied text styling.

- Day 9: Created a simple rendering engine (box model).

- Day 10: Displayed parsed/styled content in a graphical window.

## 📖 Learning Outcomes

- Gained low-level understanding of browsers.

- Implemented networking from scratch with sockets.

- Learned parsing strategies for structured data (HTTP, HTML, CSS).

- Built a basic rendering pipeline similar to real browsers.

- Experience using CMake and external libraries (Gumbo, SDL2).
