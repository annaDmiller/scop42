#ifndef SCOP_MATERIAL_HPP
# define SCOP_MATERIAL_HPP

# include <Vec3.hpp>
# include <string>
# include <map>
# include <sstream>

class Material
{
    private:
        std::string _name = "__default__";
        Vec3 _ambient{0.25f, 0.25f, 0.25f};
        Vec3 _diffuse{0.65f, 0.65f, 0.65f};
        Vec3 _specular{0.15f, 0.15f, 0.15f};
        float _shininess = 32.0f;
        float _opacity = 1.0f;

        static bool checkVector(std::stringstream& ss, Vec3& result);

    public:
        Material() = default;
        ~Material() = default;

        bool parseMTLProperty(const std::string& type, std::stringstream& stream,
                             std::string& errMsg);

        void setName(const std::string& name);

        const std::string& getName() const;
        const Vec3& getAmbient() const;
        const Vec3& getDiffuse() const;
        const Vec3& getSpecular() const;
        const float& getShininess() const;
};

#endif