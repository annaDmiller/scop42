#ifndef SCOP_VEC3_HPP
# define SCOP_VEC3_HPP

# include <cmath>
# include <math_utils.hpp>

class Vec3
{
    private:
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;

    public:
        Vec3() = default;
        ~Vec3() = default;
        Vec3(float xValue, float yValue, float zValue);
        Vec3(const Vec3& other);

        Vec3 operator=(const Vec3& other);
        Vec3 operator+(const Vec3& other) const;
        Vec3 operator-(const Vec3& other) const;
        Vec3 operator*(float scalar) const;
        Vec3 operator/(float scalar) const;

        Vec3& operator+=(const Vec3& other);
        Vec3& operator-=(const Vec3& other);
        Vec3& operator*=(float scalar);

        float dot(const Vec3& other) const;
        Vec3 cross(const Vec3& other) const;

        float length() const;

        // Returns a unit vector. A zero-length vector returns (0, 0, 0).
        Vec3 normalized() const;

        float getX() const;
        float getY() const;
        float getZ() const;

        void compareAndSetMax(const Vec3& cmp);
        void compareAndSetMin(const Vec3& cmp);
        static Vec3 calculateAvVec(const Vec3& fst, const Vec3& snd);

        //void setX(float value);
        //void setY(float value);
        //void setZ(float value);
        
        static float dot(const Vec3& a, const Vec3& b);
        static Vec3 cross(const Vec3& a, const Vec3& b);

        bool isValidVector() const;
};

Vec3 operator*(float scalar, const Vec3& vector);

#endif
