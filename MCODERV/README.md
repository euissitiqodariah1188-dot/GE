# MCODERV AI System v1.0

**Pure C/C++ AI - No External Libraries | No API Keys | No Pre-trained Models**

## Features

- **20 Neural Networks** - Interconnected networks for parallel processing
- **Virtual Processor A200** - Advanced mathematical calculations and bug detection
- **Tokenizer System** - Breaks down text into tokens for analysis
- **Pattern Matching** - Finds relevant responses from training data
- **Chat Management** - Save, load, and manage multiple chat sessions
- **File Operations** - Create, edit, and manage files
- **Command Execution** - Safe CMD command execution with security checks
- **Memory Efficient** - Uses less than 1GB RAM

## Architecture

### Core Components

1. **MCODERV Core** - Main AI system structure
2. **20 Neural Networks**:
   - Tokenizer, PatternMatcher, ResponseGenerator
   - CodeAnalyzer, BugDetector, MathCalculator
   - LanguageProcessor, ContextKeeper, MemoryManager
   - FileHandler, CommandExecutor, DataExtractor
   - KeywordMatcher, LogicBuilder, SyntaxChecker
   - OptimizationCore, LearningModule, ChatManager
   - SecurityGuard, KernelController

3. **Virtual Processor A200**:
   - Complex mathematical calculations
   - Bug detection and fixing
   - Performance optimization

4. **Data Files** (5 files):
   - `conversation_en.txt` - English conversations
   - `conversation_id.txt` - Indonesian conversations
   - `c_keywords.txt` - C language keywords
   - `cpp_keywords.txt` - C++ language keywords
   - `c_libraries.txt` - C/C++ libraries

## Installation

### Requirements
- GCC or G++ compiler
- Make (optional)
- Standard C library

### Build Instructions

```bash
# Navigate to MCODERV directory
cd MCODERV

# Build the AI
make

# Or compile manually
gcc -Wall -O2 -std=c11 src/mcoderv.c src/main.c -o mcoderv -lm
```

## Usage

### Starting the AI

```bash
# Run the executable
./mcoderv

# In the command interface, type:
CMD> mcoderv activate
```

### Available Commands

| Command | Description |
|---------|-------------|
| `mcoderv activate` | Activate the AI system |
| `open new chat` | Start a new chat session |
| `list saved chat` | List all saved chats |
| `open saved chat <number>` | Open a specific saved chat |
| `create file <path>` | Create a new file |
| `edit file <path>` | Edit an existing file |
| `create zip <name>` | Create ZIP of output files |
| `run <command>` | Execute a safe command |
| `help` | Show help message |
| `exit` | Exit MCODERV |

### Interactive Mode

After activation, you can chat directly:

```
You> Hello, can you help me with C programming?

MCODERV> I can help you with:
1. Creating C/C++ projects
2. Explaining C/C++ concepts
3. Debugging code
4. Managing files and folders
5. Executing safe commands
Just ask me anything!
```

### Chat History

The AI automatically saves all conversations. You can:
- Scroll up/down to view chat history
- Type `history` to see current session
- Type `save chat` to save and start new chat
- Use `list saved chat` to view saved chats
- Use `open saved chat 1` to open chat #1

## Security Features

- **Illegal Command Blocking** - Dangerous commands are blocked
- **Safe Command Execution** - Only file/directory commands allowed
- **No External Connections** - Completely offline operation
- **Memory Safety** - No memory leaks, proper cleanup

## Technical Specifications

- **Language**: Pure C (C11 standard)
- **Memory Usage**: < 100MB typical, max 1GB limit
- **Token Capacity**: 5000 tokens
- **Chat History**: 1000 entries per session
- **Saved Chats**: Up to 100 sessions
- **Neural Networks**: 20 networks × 100 nodes each

## File Structure

```
MCODERV/
├── src/
│   ├── mcoderv.h      # Header file
│   ├── mcoderv.c      # Core implementation
│   └── main.c         # Main entry point
├── data/
│   ├── conversation_en.txt
│   ├── conversation_id.txt
│   ├── c_keywords.txt
│   ├── cpp_keywords.txt
│   └── c_libraries.txt
├── output/            # Created files
├── chats/             # Saved chat sessions
├── Makefile
└── README.md
```

## How It Works

1. **Initialization**: AI loads and initializes 20 neural networks
2. **Activation**: Loads training data from 5 text files
3. **Tokenization**: Input text is broken into tokens
4. **Neural Processing**: All 20 networks process the input
5. **Relevance Calculation**: Mathematical scoring finds best matches
6. **Response Generation**: Pattern matching generates appropriate response
7. **Chat Storage**: Conversation saved to history

## Mathematical Foundation

The AI uses complex array mathematics:
- Statistical analysis (mean, variance, std deviation)
- Vector operations for token comparison
- Relevance scoring algorithms
- Pattern matching with confidence scores

## License

This is a custom AI system built with pure C/C++.
No external libraries or dependencies required.

---

**MCODERV v1.0** - Smart, Lightweight, Pure C/C++ AI
