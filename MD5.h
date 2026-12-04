#pragma once
#include <string>
#include <cstdint>
#include <ostream>

class MD5 {
    unsigned char buffer[64]{};
    unsigned char digest[16]{};
    std::uint32_t count[2]{};
    std::uint32_t state[4]{};
    bool finalized = false;
    void init();
    void transform(const unsigned char block[64]);
    static std::uint32_t rotate_left(std::uint32_t x, int n);
    static std::uint32_t F(std::uint32_t x, std::uint32_t y, std::uint32_t z);
    static std::uint32_t G(std::uint32_t x, std::uint32_t y, std::uint32_t z);
    static std::uint32_t H(std::uint32_t x, std::uint32_t y, std::uint32_t z);
    static std::uint32_t I(std::uint32_t x, std::uint32_t y, std::uint32_t z);
    static void encode(unsigned char* output, const std::uint32_t* input, int length);
    static void decode(std::uint32_t* output, const unsigned char* input, int length);

    static void FF(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t x,
                   int shift, std::uint32_t constant);
    static void GG(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t x,
                   int shift, std::uint32_t constant);
    static void HH(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t x,
                   int shift, std::uint32_t constant);
    static void II(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t x,
                   int shift, std::uint32_t constant);

public:
    using uint1 = unsigned char;
    using uint4 = std::uint32_t;
    using size_type = std::size_t;
    MD5();
    explicit MD5(const std::string& text);
    void update(const unsigned char* input, std::size_t length);
    void update(const char* input, std::size_t length);
    MD5& finalize();
    std::string hexdigest() const;

    friend std::ostream& operator<<(std::ostream& out, const MD5& value) { return out << value.hexdigest(); }
};

std::string md5(const std::string& text);
