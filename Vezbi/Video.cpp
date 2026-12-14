#include <iostream>
#include <cstdint>
#include <algorithm>
#include <utility>
#include <stdexcept>

#define f first
#define s second

using namespace std;

struct Pixel
{
    uint8_t R;
    uint8_t G;
    uint8_t B;
};

class Image
{
private:
    Pixel *pixels = nullptr;
    int h;
    int w;

public:
    Image(const Pixel *pixels_ = nullptr, const int h_ = 0, const int w_ = 0) : h(h_), w(w_)
    {
        if (!pixels_)
        {
            pixels = new Pixel[h_ * w_];
            return;
        }
        pixels = new Pixel[h * w];
        for (int i = 0; i < h * w; i++) pixels[i] = pixels_[i];
    }

    Image(const Image &im) : h(im.h), w(im.w)
    {
        pixels = new Pixel[h * w];
        for (int i = 0; i < h * w; i++) pixels[i] = im.pixels[i];
    }

    ~Image() { delete[] pixels; }

    Image &operator=(const Image &im)
    {
        if (&im == this) return *this;

        h = im.h;
        w = im.w;
        delete[] pixels;
        pixels = new Pixel(w * h);
        for (int i = 0; i < h * w; i++) pixels[i] = im.pixels[i];

        return *this;
    }

    friend ostream &operator<<(ostream &out, const Image &im)
    {
        for (int i = 0; i < im.h; i++)
        {
            for (int j = 0; j < im.w; j++)
            {
                out << "(" << static_cast<int>(im.pixels[i * im.w + j].R) << " "
                        << static_cast<int>(im.pixels[i * im.w + j].G) << " "
                        << static_cast<int>(im.pixels[i * im.w + j].B) << ") ";
            }
            out << "\n";
        }

        return out;
    }

    Image crop(pair<int, int> a, pair<int, int> b)
    {
        if (a.f < 0) a.f = 0;
        if (a.s < 0) a.s = 0;
        if (b.f < 0) b.f = 0;
        if (b.s < 0) b.s = 0;

        if (a.f > h) a.f = h - 1;
        if (a.s > w) a.s = w - 1;
        if (b.f > h) b.f = h - 1;
        if (b.s > w) b.s = w - 1;

        int bottomRow = min(a.f, b.f);
        int topRow = max(a.f, b.f);
        int leftCol = min(a.s, b.s);
        int rightCol = max(a.s, b.s);

        int height = topRow - bottomRow + 1;
        int width = rightCol - leftCol + 1;

        Image im(nullptr, height, width);

        for (int i = 0; i < height; i++)
        {
            for (int j = 0; j < width; j++)
                im.pixels[i * width + j] = this->pixels[(bottomRow + i) * this->w + leftCol + j];
        }

        return im;
    }

    void operator++()
    {
        for (int i = 0; i < h; i++)
        {
            for (int j = 0; j < w; j++)
            {
                this->pixels[i * w + j].R = min(255, static_cast<int>(this->pixels[i * w + j].R * 1.1));
                this->pixels[i * w + j].G = min(255, static_cast<int>(this->pixels[i * w + j].G * 1.1));
                this->pixels[i * w + j].B = min(255, static_cast<int>(this->pixels[i * w + j].B * 1.1));
            }
        }
    }

    void operator--()
    {
        for (int i = 0; i < h; i++)
        {
            for (int j = 0; j < w; j++)
            {
                this->pixels[i * w + j].R *= 0.9;
                this->pixels[i * w + j].G *= 0.9;
                this->pixels[i * w + j].B *= 0.9;
            }
        }
    }

    friend Image operator+(Image im1, Image im2);
};

Image operator+(Image im1, Image im2)
{
    if (im1.h != im2.h || im1.w != im2.w) throw invalid_argument("Images are not the same size");

    Image im = im1;

    for (int i = 0; i < im.h; i++)
    {
        for (int j = 0; j < im.w; j++)
        {
            im.pixels[i * im.w + j].R = (im1.pixels[i * im.w + j].R + im2.pixels[i * im.w + j].R) / 2;
            im.pixels[i * im.w + j].G = (im1.pixels[i * im.w + j].G + im2.pixels[i * im.w + j].G) / 2;
            im.pixels[i * im.w + j].B = (im1.pixels[i * im.w + j].B + im2.pixels[i * im.w + j].B) / 2;
        }
    }

    return im;
}

class Video
{
private:
    int frames;
    Image *images = nullptr;

public:
    Video(const int frames_ = 0, const Image *images_ = nullptr) : frames(frames_)
    {
        if (!images_)
        {
            images = new Image[frames];
            return;
        }

        images = new Image[frames];
        for (int i = 0; i < frames; i++) images[i] = images_[i];
    }

    Video(const Video &vid) : frames(vid.frames)
    {
        images = new Image[frames];
        for (int i = 0; i < frames; i++) images[i] = vid.images[i];
    }

    ~Video() { delete[] images; }

    Video &operator=(const Video &vid)
    {
        if (&vid == this) return *this;

        frames = vid.frames;
        delete[] images;
        images = new Image[frames];
        for (int i = 0; i < frames; i++) images[i] = vid.images[i];

        return *this;
    }

    friend ostream &operator<<(ostream &out, const Video &vid)
    {
        for (int i = 0; i < vid.frames; i++) out << vid.images[i] << "\n";
        return out;
    }

    Image printFrame(int frame)
    {
        if (frame < 0 || frame >= frames) throw invalid_argument("Can't find given frame");
        return images[frame];
    }
};

int main()
{
    Pixel p1[] = {{255, 100, 50}, {100, 150, 200},
                  {50, 50, 50}, {0, 100, 255}};

    Pixel p2[] = {{100, 200, 150}, {200, 100, 50},
                  {150, 150, 150}, {255, 0, 0}};

    Image im1(p1, 2, 2);
    Image im2(p2, 2, 2);

    cout << "Image 1:\n" << im1 << endl;
    cout << "Image 2:\n" << im2 << endl;

    // Copy constructor
    Image im3(im1);

    // Operator =
    im3 = im2;

    // Crop
    Image cropped = im1.crop({0, 0}, {1, 1});
    cout << "Cropped image:\n" << cropped << endl;

    // Operator ++
    ++im1;
    cout << "Brighter image:\n" << im1 << endl;

    // Operator --
    --im1;
    cout << "Darker image:\n" << im1 << endl;

    // Operator +
    Image combined = im1 + im2;
    cout << "Combined image:\n" << combined << endl;

    // Video constructor
    Image frames[] = {im1, im2, cropped};
    Video vid(3, frames);

    cout << "Video:\n" << vid << endl;

    // Video copy constructor
    Video vid2(vid);

    // Video operator =
    Video vid3;
    vid3 = vid2;

    // Print frame
    cout << "Frame 1:\n" << vid.printFrame(1) << endl;

    return 0;
}