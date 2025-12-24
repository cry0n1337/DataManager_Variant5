#include <iostream>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <cctype>

template <typename T>
class DataManager {
protected:
    static const size_t CAPACITY = 64;
    T data[CAPACITY];
    size_t size = 0;

    void dumpToFile() {
        std::ofstream ofs("dump.dat", std::ios::binary | std::ios::app);
        ofs.write(reinterpret_cast<char*>(data), sizeof(T) * size);
        size = 0;
    }

    void loadFromFile() {
        std::ifstream ifs("dump.dat", std::ios::binary);
        if (!ifs) return;

        ifs.read(reinterpret_cast<char*>(data), sizeof(T) * CAPACITY);
        size = ifs.gcount() / sizeof(T);

        ifs.close();
        std::ofstream ofs("dump.dat", std::ios::trunc); 
    }

public:
    void push(const T& elem) {
        if (size == CAPACITY) {
            dumpToFile();
        }
        for (size_t i = size; i > 0; --i) {
            data[i] = data[i - 1];
        }
        data[0] = elem;
        ++size;
    }

    void push(const T elems[], size_t n) {
        for (size_t i = 0; i < n; ++i)
            push(elems[i]);
    }

    T peek() const {
        if (size % 2 == 0 || size == 0)
            return T{};
        return data[size / 2];
    }

    T pop() {
        if (size == 0) {
            loadFromFile();
            if (size == 0)
                return T{};
        }

        size_t index = (size % 2 == 0) ? (size / 2 - 1) : (size / 2);
        T result = data[index];

        for (size_t i = index; i < size - 1; ++i)
            data[i] = data[i + 1];

        --size;

        if (size == 0)
            loadFromFile();

        return result;
    }

    size_t getSize() const { return size; }

    const T* begin() const { return data; }
    const T* end() const { return data + size; }
};


template <>
class DataManager<char> {
private:
    static const size_t CAPACITY = 64;
    char data[CAPACITY];
    size_t size = 0;

    char normalize(char c) {
        return std::ispunct(static_cast<unsigned char>(c)) ? '_' : c;
    }

    void dumpToFile() {
        std::ofstream ofs("dump.dat", std::ios::binary | std::ios::app);
        ofs.write(reinterpret_cast<char*>(data), size);
        size = 0;
    }

    void loadFromFile() {
        std::ifstream ifs("dump.dat", std::ios::binary);
        if (!ifs) return;

        ifs.read(data, CAPACITY);
        size = ifs.gcount();

        ifs.close();
        std::ofstream ofs("dump.dat", std::ios::trunc);
    }

public:
    void push(char c) {
        if (size == CAPACITY)
            dumpToFile();

        for (size_t i = size; i > 0; --i)
            data[i] = data[i - 1];

        data[0] = normalize(c);
        ++size;
    }

    void push(const char elems[], size_t n) {
        for (size_t i = 0; i < n; ++i)
            push(elems[i]);
    }

    char peek() const {
        if (size == 0 || size % 2 == 0)
            return 0;
        return data[size / 2];
    }

    char pop() {
        if (size == 0) {
            loadFromFile();
            if (size == 0)
                return 0;
        }

        size_t index = (size % 2 == 0) ? (size / 2 - 1) : (size / 2);
        char result = data[index];

        for (size_t i = index; i < size - 1; ++i)
            data[i] = data[i + 1];

        --size;

        if (size == 0)
            loadFromFile();

        return result;
    }

    char popUpper() {
        return std::toupper(static_cast<unsigned char>(pop()));
    }

    char popLower() {
        return std::tolower(static_cast<unsigned char>(pop()));
    }

    const char* begin() const { return data; }
    const char* end() const { return data + size; }
};



int main() {
    DataManager<int> di;
    int ia[] = { 1, 2, 3, 4, 5 };
    di.push(ia, 5);

    std::cout << "Int container: ";
    std::copy(di.begin(), di.end(), std::ostream_iterator<int>(std::cout, " "));
    std::cout << "\npeek = " << di.peek() << "\npop = " << di.pop() << "\n\n";

    DataManager<double> dd;
    double da[] = { 1.1, 2.2, 3.3, 4.4 };
    dd.push(da, 4);

    std::cout << "Double container: ";
    std::copy(dd.begin(), dd.end(), std::ostream_iterator<double>(std::cout, " "));
    std::cout << "\npeek = " << dd.peek() << "\npop = " << dd.pop() << "\n\n";

    DataManager<char> dc;
    const char ca[] = "a,b.C!";
    dc.push(ca, 6);

    std::cout << "Char container: ";
    std::copy(dc.begin(), dc.end(), std::ostream_iterator<char>(std::cout, " "));
    std::cout << "\npopUpper = " << dc.popUpper()
        << "\npopLower = " << dc.popLower() << "\n";

    return 0;
}
