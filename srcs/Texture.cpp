#include "Texture.hpp"

Texture::~Texture()
{
    releaseGPU();
}

bool Texture::readToken(std::istream& stream, std::string& token)
{
    token.clear();
    const int eof = std::char_traits<char>::eof();
    int c;
    // Skip whitespace and comments before a header token.
    while ((c = stream.peek()) != eof)
    {
        if (std::isspace(static_cast<unsigned char>(c)))
            stream.get();
        else if (c == '#')
            stream.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        else
            break;
    }
    // Leave the delimiter unread, especially after maxval.
    while ((c = stream.peek()) != eof && c != '#'
           && !std::isspace(static_cast<unsigned char>(c)))
    {
        if (token.size() >= 32)
            return false;
        token.push_back(static_cast<char>(stream.get()));
    }
    return !token.empty();
}

bool Texture::parsePositiveInteger(const std::string& token, int& result)
{
    if (token.empty())
        return false;
    int value = 0;
    for (char c : token)
    {
        if (c < '0' || c > '9')
            return false;
        const int digit = c - '0';
        if (value > (std::numeric_limits<int>::max() - digit) / 10)
            return false;
        value = value * 10 + digit;
    }
    if (value == 0)
        return false;
    result = value;
    return true;
}

bool Texture::parsePPM(const std::string& path)
{
    std::ifstream file(path, std::ios::binary);
    if (!file)
    {
        _err = "Cannot open texture: " + path;
        return false;
    }
    std::string token;
    if (!readToken(file, token) || token != "P6")
    {
        _err = "Expected binary PPM (P6).";
        return false;
    }
    if (!readToken(file, token) || !parsePositiveInteger(token, _width)
        || !readToken(file, token) || !parsePositiveInteger(token, _height))
    {
        _err = "Invalid PPM dimensions.";
        return false;
    }
    if (!readToken(file, token) || token != "255")
    {
        _err = "Only PPM maxval 255 is supported.";
        return false;
    }
    // Consume exactly one separator. Further bytes are binary pixels,
    // which may themselves equal whitespace or '#'.
    const int separator = file.get();
    if (separator == std::char_traits<char>::eof()
        || !std::isspace(static_cast<unsigned char>(separator)))
    {
        _err = "Missing PPM raster separator.";
        return false;
    }
    const std::size_t w = static_cast<std::size_t>(_width);
    const std::size_t h = static_cast<std::size_t>(_height);
    constexpr std::size_t maxBytes = 64u * 1024u * 1024u;
    if (w > maxBytes / 3 / h)
    {
        _err = "Texture exceeds the 64 MiB pixel data limit.";
        return false;
    }
    const std::size_t size = w * h * 3;
    _pixels.resize(size);
    if (!file.read(reinterpret_cast<char*>(_pixels.data()),
                   static_cast<std::streamsize>(size)))
    {
        _err = "Incomplete PPM pixel data.";
        return false;
    }
    return true;
}

void Texture::flipVertically()
{
    const std::size_t row = static_cast<std::size_t>(_width) * 3;
    for (int y = 0; y < _height / 2; ++y)
    {
        auto top = _pixels.begin() + static_cast<std::size_t>(y) * row;
        auto bottom = _pixels.begin() + static_cast<std::size_t>(_height - 1 - y) * row;
        std::swap_ranges(top, top + row, bottom);
    }
}

bool Texture::load(const std::string& path)
{
    // Do not silently replace CPU data while a GPU texture is active.
    _err.clear();
    if (isUploaded())
    {
        _err = "Release the GPU texture before loading another image.";
        return false;
    }
    clearCPUData();
    try
    {
        if (parsePPM(path))
        {
            flipVertically();
            return true;
        }
    }
    catch (const std::bad_alloc&)
    {
        _err = "Not enough memory to load texture.";
    }
    clearCPUData();
    return false;
}

void Texture::clearCPUData()
{
    std::vector<unsigned char>().swap(_pixels);
    if (!isUploaded())
        _width = _height = 0;
}

bool Texture::uploadToGPU()
{
    _err.clear();
    if (isUploaded())
        return true;
    if (!isLoaded())
    {
        _err = "No CPU texture data to upload.";
        return false;
    }
    if (glGetError() != GL_NO_ERROR)
    {
        _err = "Pending OpenGL error before texture upload.";
        return false;
    }
    GLint maxSize = 0;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxSize);
    if (_width > maxSize || _height > maxSize)
    {
        _err = "Texture dimensions exceed GPU limits.";
        return false;
    }
    GLint previousBinding = 0, previousAlignment = 4;
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousBinding);
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &previousAlignment);
    glGenTextures(1, &_id);
    if (_id == 0)
    {
        _err = "Failed to generate OpenGL texture.";
        return false;
    }
    glBindTexture(GL_TEXTURE_2D, _id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // RGB rows are not necessarily multiples of four bytes.
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, _width, _height, 0,
                 GL_RGB, GL_UNSIGNED_BYTE, _pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);
    glPixelStorei(GL_UNPACK_ALIGNMENT, previousAlignment);
    glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(previousBinding));
    if (glGetError() != GL_NO_ERROR)
    {
        releaseGPU();
        _err = "OpenGL texture upload failed.";
        return false;
    }
    return true;
}

void Texture::releaseGPU()
{
    if (_id != 0)
    {
        glDeleteTextures(1, &_id);
        _id = 0;
    }
    if (!isLoaded())
        _width = _height = 0;
}

void Texture::bind(GLuint unit) const
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, _id);
}

bool Texture::isLoaded() const { return !_pixels.empty(); }
bool Texture::isUploaded() const { return _id != 0; }
GLuint Texture::getID() const { return _id; }
int Texture::getWidth() const { return _width; }
int Texture::getHeight() const { return _height; }
const std::string& Texture::getError() const { return _err; }
