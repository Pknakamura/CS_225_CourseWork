#include "StickerSheet.h"

StickerSheet::StickerSheet(const Image& picture){
    base_image_ = picture;
    stickers_ = std::vector<Image*>();
    x_pos_ = std::vector<int>();
    y_pos_ = std::vector<int>();
}

int StickerSheet::addSticker(Image& sticker, int x, int y){
    stickers_.push_back(&sticker);
    x_pos_.push_back(x);
    y_pos_.push_back(y);

    return stickers_.size() - 1;
}

int StickerSheet::setStickerAtLayer(Image& sticker, unsigned layer, int x, int y){
    if(layer < stickers_.size()){
        stickers_[layer] = &sticker;
        x_pos_[layer] = x;
        y_pos_[layer] = y;

        return layer;
    }

    stickers_.push_back(&sticker);
    x_pos_.push_back(x);
    y_pos_.push_back(y);

    return stickers_.size() - 1;
}

bool StickerSheet::translate(unsigned index, int x, int y){
    if(index >= stickers_.size()){
        return false;
    }

    x_pos_[index] = x;
    y_pos_[index] = y;

    return true;
}

void StickerSheet::removeSticker(unsigned index){
    if(index >= stickers_.size()){
        return;
    }

    stickers_.erase(stickers_.begin() + index);
    x_pos_.erase(x_pos_.begin() + index);
    y_pos_.erase(y_pos_.begin() + index);
}

Image* StickerSheet::getSticker(unsigned index){
    if(index >= stickers_.size()){
        return NULL;
    }

    return stickers_[index];
}

int StickerSheet::layers() const{
    return stickers_.size();
}

Image StickerSheet::render() const{
    int x_min = 0;
    int x_max = base_image_.width();
  
    int y_min = 0;
    int y_max = base_image_.height();

    for(unsigned int i = 0; i < stickers_.size(); i++){
        x_min = (x_pos_[i] < x_min) ? x_pos_[i] : x_min;
        x_max = (x_pos_[i] + (int)stickers_[i]->width() > x_max) ? x_pos_[i] + (int)stickers_[i]->width() : x_max;

        y_min = (y_pos_[i] < y_min) ? y_pos_[i] : y_min;
        y_max = (y_pos_[i] + (int)stickers_[i]->height() > y_max) ? y_pos_[i] + (int)stickers_[i]->height() : y_max;
    }

    Image to_return = Image(x_max - x_min, y_max - y_min);

    for(unsigned int y = 0; y < base_image_.height(); y++){
        for(unsigned int x = 0; x < base_image_.width(); x++){
            to_return.getPixel(x - x_min,y - y_min) = base_image_.getPixel(x, y);
        }
    }

    for(unsigned int i = 0; i < stickers_.size(); i++){
        for(unsigned int y = 0; y < stickers_[i]->height(); y++){
            for(unsigned int x = 0; x < stickers_[i]->width(); x++){
                cs225::HSLAPixel& cur = stickers_[i]->getPixel(x, y);
                if(cur.a != 0){
                    to_return.getPixel(x_pos_[i] - x_min + x, y_pos_[i] - y_min + y) = cur;
                }
            }
        }
    }

    return to_return;
}