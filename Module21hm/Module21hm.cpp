#include <iostream>
#include <cstdio>

class FileHandler
{
public:
    virtual void Display(const char* path) {
        FILE* file = nullptr;
        if (fopen_s(&file, path, "rb") != 0 || !file) {
            std::cout << "Error: Failed to open file " << path << std::endl;
            return;
        }

        char ch;
        while (fread(&ch, 1, 1, file) == 1) {
            std::cout << ch;
        }

        fclose(file);
    }
	virtual ~FileHandler() = default;
};

class ASCIIFileHandler : public FileHandler
{
public:
    void Display(const char* path) override {
        FILE* file = nullptr;
        if (fopen_s(&file, path, "rb") != 0 || !file) {
            std::cout << "Error: Failed to open file " << path << std::endl;
            return;
        }

        unsigned char ch;
        int count = 0;
        while (fread(&ch, 1, 1, file) == 1) {
            if (ch < 10) std::cout << "  ";
            else if (ch < 100) std::cout << " ";
            std::cout << (int)ch << " ";

            count++;

            if (count % 10 == 0) {
                std::cout << std::endl;
            }
        }

        if (count % 10 != 0) {
            std::cout << std::endl;
        }
        fclose(file);
    }

};

class BinaryFileHandler : public FileHandler
{
    void Display(const char* path) override {
        FILE* file = nullptr;
        if (fopen_s(&file, path, "rb") != 0 || !file) {
            std::cout << "Error: Failed to open file " << path << std::endl;
            return;
        }

        unsigned char ch;
        int count = 0;
        while (fread(&ch, 1, 1, file) == 1) {
            for (int i = 7; i >= 0; i--) {
                std::cout << ((ch >> i) & 1);
            }
            std::cout << " ";

            count++;

            if (count % 4 == 0) {
                std::cout << std::endl;
            }
        }

        if (count % 4 != 0) {
            std::cout << std::endl;
        }
        fclose(file);
    }
};

class HexFileHandler : public FileHandler
{
    void Display(const char* path) override {
        FILE* file = nullptr;
        if (fopen_s(&file, path, "rb") != 0 || !file) {
            std::cout << "Error: Failed to open file " << path << std::endl;
            return;
        }

        unsigned char ch;
        int count = 0;
        while (fread(&ch, 1, 1, file) == 1) {
            int firstDigit = (ch >> 4) & 0x0F;
            int secondDigit = ch & 0x0F;

            if (firstDigit < 10) std::cout << (char)('0' + firstDigit);
            else std::cout << (char)('A' + firstDigit - 10);

            if (secondDigit < 10) std::cout << (char)('0' + secondDigit);
            else std::cout << (char)('A' + secondDigit - 10);

            std::cout << " ";

            count++;

            if (count % 16 == 0) {
                std::cout << std::endl;
            }
        }

        if (count % 16 != 0) {
            std::cout << std::endl;
        }
        fclose(file);
    }
};

void demonstrateFileHandlers(const char* filename) {
    FileHandler* handlers[] = {
        new FileHandler(),
        new ASCIIFileHandler(),
        new BinaryFileHandler(),
        new HexFileHandler()
    };

    const char* types[] = {
        "Base class (text output)",
        "ASCII codes",
        "Binary format",
        "Hexadecimal format"
    };

    for (int i = 0; i < 4; ++i) {
        std::cout << "\n=== " << types[i] << " ===" << std::endl;
        handlers[i]->Display(filename);
        std::cout << std::endl;
    }

    for (int i = 0; i < 4; ++i) {
        delete handlers[i];
    }
}

int main()
{
	const char* testFile = "test.txt";

	FILE* file = nullptr;
    if (fopen_s(&file,testFile, "w") == 0 && file) {
		fputs("Hello, World!\nThis is a test file.\n1234567890\n", file);
        fclose(file);
	}

    demonstrateFileHandlers(testFile);
}