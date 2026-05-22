<div align="center">

# 📄 PDF Translator

[![License](https://img.shields.io/badge/license-AGPL--3.0-blue.svg)](LICENSE)
[![Python Version](https://img.shields.io/badge/python-3.10%2B-blue)](https://www.python.org/)

**A powerful tool to translate PDF files while preserving their original layout and math formatting.**

[Features](#features) • [Installation](#installation) • [Usage](#usage) • [License](#license)

</div>

## ✨ Features

- 📑 **Layout Preservation:** Maintains the original structure, formatting, and layout of your PDF documents.
- 🧮 **Math & Formula Support:** Safely processes mathematical equations, ensuring they remain intact post-translation.
- ⚡ **High Performance:** Utilizes advanced parsing and translation pipelines for quick, accurate results.
- 🌍 **Multiple Translation Engines:** Supports deep integration with powerful backend services for high-quality translations.

## 🚀 Installation

You can install the tool directly using pip from this repository:

```bash
git clone https://github.com/yourusername/pdf-translator.git
cd pdf-translator
pip install .
```

Make sure you have Python 3.10 or higher.

## 💻 Usage

To start translating a PDF document, simply run:

```bash
pdf-translator path/to/your/document.pdf
```

The translated document will be generated with the layout fully intact. Advanced options are available via the command-line interface. Use `--help` to see all available commands and options:

```bash
pdf-translator --help
```

## 🛠️ Advanced Configuration

If you're looking to run the tool with more complex setups (like using the web GUI or Celery workers), you can install the optional dependencies:

```bash
pip install .[backend]
```

## 📜 License

This project is licensed under the **AGPL-3.0 License**. See the [LICENSE](LICENSE) file for more details.

---

<div align="center">
Made with ❤️ by Byaidu and contributors.
</div>
