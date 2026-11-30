#ifndef SCOP_VEC2_HPP
# define SCOP_VEC2_HPP

# include <cmath>
# include <math_utils.hpp>

class Vec2
{
    private:
        float x = 0.0f;
        float y = 0.0f;

    public:
        Vec2() = default;
        ~Vec2() = default;
        Vec2(float xValue, float yValue);
        Vec2(const Vec2& other);
    
        float getX() const;
        float getY() const;

        bool isValidVector() const;
};


#endif
