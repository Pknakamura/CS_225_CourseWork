#include "Image.h"

const int Illini_Orange = 11;
const int Illini_Blue = 216;

void Image::lighten(double amount){
    for(unsigned int y = 0; y < this->height(); y++){
        for(unsigned int x = 0; x < this->width(); x++){
            cs225::HSLAPixel& cur = this->getPixel(x,y);

            if(cur.l + amount <= 0){
                cur.l = 0;
            } else if ((cur.l + amount >= 1)){
                cur.l = 1;
            } else {
                cur.l += amount;
            }
        }
    }
}

void Image::saturate(double amount){
    for(unsigned int y = 0; y < this->height(); y++){
        for(unsigned int x = 0; x < this->width(); x++){
            cs225::HSLAPixel& cur = this->getPixel(x,y);

            if(cur.s + amount <= 0){
                cur.s = 0;
            } else if ((cur.s + amount >= 1)){
                cur.s = 1;
            } else {
                cur.s += amount;
            }
        }
    }
}

void Image::rotateColor(double degrees){
    for(unsigned int y = 0; y < this->height(); y++){
        for(unsigned int x = 0; x < this->width(); x++){
            cs225::HSLAPixel& cur = this->getPixel(x,y);

            cur.h = (cur.h + degrees) - (360.0 * std::floor((cur.h + degrees) / 360));
        }
    }
}

void Image::illinify(){
    for(unsigned int y = 0; y < this->height(); y++){
        for(unsigned int x = 0; x < this->width(); x++){
            cs225::HSLAPixel& cur = this->getPixel(x,y);

            if(std::abs(cur.h - Illini_Blue) > std::abs(cur.h - Illini_Orange)){
                cur.h = Illini_Orange;
            } else {
                cur.h = Illini_Blue;
            }
        }
    }
}

void Image::scale(unsigned w, unsigned h){
    float x_scale = ((float)w) / ((float)this->width());
    float y_scale = ((float)h) / ((float)this->height());
    float scale = (x_scale > y_scale) ? y_scale : x_scale;

    unsigned int max_height (this->height() * scale);
    unsigned int max_width  (this->width() * scale);

    Image to_return = Image(max_width,max_height);

    for(unsigned int y = 0; y < max_height; y++){
        for(unsigned int x = 0; x < max_width; x++){
            cs225::HSLAPixel& cur = to_return.getPixel(x,y);
            cur = this->getPixel((unsigned int)(x / scale),(unsigned int)(y / scale));
        }
    }

    (*this) = to_return;
}

void Image::scale(double factor){
    scale((unsigned)(this->width() * factor), (unsigned)(this->height() * factor));
}