#include "MD5.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <stdexcept>

void MD5::init() {
    state[0] = 0x67452301;
    state[1] = 0xefcdab89;
    state[2] = 0x98badcfe;
    state[3] = 0x10325476;
}

MD5::MD5() {
    init();
}

MD5::MD5(const std::string& text) {
    init();
    update(text.data(), text.size());
    finalize();
}

std::uint32_t MD5::F(std::uint32_t x, std::uint32_t y, std::uint32_t z) {
    return (x & y) | (~x & z);
}

std::uint32_t MD5::G(std::uint32_t x, std::uint32_t y, std::uint32_t z) {
    return (x & z) | (y & ~z);
}

std::uint32_t MD5::H(std::uint32_t x, std::uint32_t y, std::uint32_t z) {
    return x ^ y ^ z;
}

std::uint32_t MD5::I(std::uint32_t x, std::uint32_t y, std::uint32_t z) {
    return y ^ (x | ~z);
}

std::uint32_t MD5::rotate_left(std::uint32_t x, int n) {
    return (x << n) | (x >> (32 - n));
}

void MD5::encode(unsigned char* out, const std::uint32_t* in, int length) {
    for (int i = 0; i < length; ++i) {
        out[i] = static_cast<unsigned char>(in[i / 4] >> (8 * (i % 4)));
    }
}

void MD5::decode(std::uint32_t* out, const unsigned char* in, int length) {
    for (int i = 0; i < length / 4; ++i) {
        out[i] = 0;
        for (int j = 0; j < 4; ++j) {
            out[i] |= std::uint32_t(in[i * 4 + j]) << (8 * j);
        }
    }
}

void MD5::transform(const unsigned char block[64]) {
    std::uint32_t words[16];
    decode(words, block, 64);
    std::uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
    const int shifts[4][4] = {{7, 12, 17, 22}, {5, 9, 14, 20}, {4, 11, 16, 23}, {6, 10, 15, 21}};
    for (int n = 0; n < 64; ++n) {
        std::uint32_t f;
        int index;
        if (n < 16) {
            f = F(b, c, d);
            index = n;
        } else if (n < 32) {
            f = G(b, c, d);
            index = (5 * n + 1) % 16;
        } else if (n < 48) {
            f = H(b, c, d);
            index = (3 * n + 5) % 16;
        } else {
            f = I(b, c, d);
            index = (7 * n) % 16;
        }
        auto constant = static_cast<std::uint32_t>(std::abs(std::sin(n + 1)) * 4294967296.0);
        std::uint32_t next = b + rotate_left(a + f + constant + words[index], shifts[n / 16][n % 4]);
        a = d;
        d = c;
        c = b;
        b = next;
    }
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

void MD5::update(const char* input, std::size_t length) {
    update(reinterpret_cast<const unsigned char*>(input), length);
}

void MD5::update(const unsigned char* input, std::size_t length) {
    if (finalized) {
        throw std::logic_error("Вычисление MD5 уже завершено.");
    }
    std::size_t index = (count[0] >> 3) & 63;
    std::uint64_t total = (std::uint64_t(count[1]) << 32) | count[0];
    total += std::uint64_t(length) * 8;
    count[0] = std::uint32_t(total);
    count[1] = std::uint32_t(total >> 32);
    while (length) {
        std::size_t amount = std::min(length, 64 - index);
        std::memcpy(buffer + index, input, amount);
        input += amount;
        length -= amount;
        index += amount;
        if (index == 64) {
            transform(buffer);
            index = 0;
        }
    }
}

MD5& MD5::finalize() {
    if (finalized) {
        return *this;
    }
    unsigned char bits[8];
    encode(bits, count, 8);
    unsigned char padding[64]{};
    padding[0] = 0x80;
    std::size_t index = (count[0] >> 3) & 63;
    update(padding, index < 56 ? 56 - index : 120 - index);
    update(bits, 8);
    encode(digest, state, 16);
    finalized = true;
    return *this;
}

std::string MD5::hexdigest() const {
    if (!finalized) {
        return "";
    }
    const char* hex = "0123456789abcdef";
    std::string result;
    for (auto value : digest) {
        result += hex[value >> 4];
        result += hex[value & 15];
    }
    return result;
}

std::string md5(const std::string& text) {
    return MD5(text).hexdigest();
}

void MD5::FF(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t x, int shift,
             std::uint32_t constant) {
    a = b + rotate_left(a + F(b, c, d) + x + constant, shift);
}

void MD5::GG(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t x, int shift,
             std::uint32_t constant) {
    a = b + rotate_left(a + G(b, c, d) + x + constant, shift);
}

void MD5::HH(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t x, int shift,
             std::uint32_t constant) {
    a = b + rotate_left(a + H(b, c, d) + x + constant, shift);
}

void MD5::II(std::uint32_t& a, std::uint32_t b, std::uint32_t c, std::uint32_t d, std::uint32_t x, int shift,
             std::uint32_t constant) {
    a = b + rotate_left(a + I(b, c, d) + x + constant, shift);
}
