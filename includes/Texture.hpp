#ifndef SCOP_TEXTURE_HPP
# define SCOP_TEXTURE_HPP

# include <glad/gl.h>
# include <vector>
# include <string>
# include <istream>
# include <algorithm>
# include <cctype>
# include <fstream>
# include <limits>
# include <new>


class Texture
{
    private:
        GLuint _id = 0;
        int _width = 0;
        int _height = 0;
        std::vector<unsigned char> _pixels;
        std::string _err;

        bool parsePPM(const std::string& path);
        static bool readToken(std::istream& stream, std::string& token);
        static bool parsePositiveInteger(const std::string& token, int& result);
        void flipVertically();

    public:
        Texture() = default;
        ~Texture();
        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        bool load(const std::string& path);
        void clearCPUData();

        bool uploadToGPU();
        void releaseGPU();
        void bind(GLuint unit = 0) const;

        bool isLoaded() const;
        bool isUploaded() const;
        GLuint getID() const;
        int getWidth() const;
        int getHeight() const;
        const std::string& getError() const;
};

#endif