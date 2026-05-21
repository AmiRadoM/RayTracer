#include <SDL3/SDL.h>
#include <cstdint>
#include <iostream>
#include <vector>
#include <math.h>
#include "camera.h"
#include "ray.h"
#include "sphere.h"

bool hit_sphere(
    Ray &ray,
    Sphere &sphere,
    float &hit_t)
{
    Vec3 oc = ray.origin - sphere.center;

    float a = ray.direction.dot(ray.direction);
    float b = 2.0f * oc.dot(ray.direction);
    float c = oc.dot(oc) - sphere.radius * sphere.radius;

    float discriminant = b * b - 4.0f * a * c;

    if (discriminant < 0.0f)
    {
        return false;
    }

    float sqrt_d = std::sqrt(discriminant);

    float t1 = (-b - sqrt_d) / (2.0f * a);
    float t2 = (-b + sqrt_d) / (2.0f * a);

    if (t1 > 0.0f)
    {
        hit_t = t1;
        return true;
    }

    if (t2 > 0.0f)
    {
        hit_t = t2;
        return true;
    }

    return false;
}

std::uint32_t render_pixel(const Camera &camera, int x, int y, int width, int height)
{

    Ray ray(camera.position + Vec3(x, y, 0), camera.direction);
    float hit_t;

    Sphere sphere1(Vec3(300, 250, 300), 200);

    if (hit_sphere(ray, sphere1, hit_t))
    {
        Vec3 hit_point = ray.origin + ray.direction * hit_t;
        Vec3 normal = (hit_point - sphere1.center).normalize();
        float hue = (1 - normal.dot(camera.direction)) / 2;

        std::uint8_t r = 255 * hue;
        std::uint8_t g = 255 * hue;
        std::uint8_t b = 255 * hue;
        std::uint8_t a = 255;

        return (static_cast<std::uint32_t>(a) << 24) |
               (static_cast<std::uint32_t>(r) << 16) |
               (static_cast<std::uint32_t>(g) << 8) |
               static_cast<std::uint32_t>(b);
    }

    Sphere sphere2(Vec3(600, 400, 100), 100);

    if (hit_sphere(ray, sphere2, hit_t))
    {
        Vec3 hit_point = ray.origin + ray.direction * hit_t;
        Vec3 normal = (hit_point - sphere2.center).normalize();
        float hue = (1 - normal.dot(camera.direction)) / 2;

        std::uint8_t r = 255 * hue;
        std::uint8_t g = 255 * hue;
        std::uint8_t b = 255 * hue;
        std::uint8_t a = 255;

        return (static_cast<std::uint32_t>(a) << 24) |
               (static_cast<std::uint32_t>(r) << 16) |
               (static_cast<std::uint32_t>(g) << 8) |
               static_cast<std::uint32_t>(b);
    }

    std::uint8_t r = static_cast<std::uint8_t>((x * 255) / width);
    std::uint8_t g = static_cast<std::uint8_t>((y * 255) / height);
    std::uint8_t b = 40;
    std::uint8_t a = 255;

    return (static_cast<std::uint32_t>(a) << 24) |
           (static_cast<std::uint32_t>(r) << 16) |
           (static_cast<std::uint32_t>(g) << 8) |
           static_cast<std::uint32_t>(b);
}

void render_raytrace_image(const Camera &camera,
                           std::vector<std::uint32_t> &pixels,
                           int width,
                           int height)
{
    pixels.resize(width * height);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {

            pixels[y * width + x] = render_pixel(camera, x, y, width, height);
        }
    }
}

int main()
{
    const int width = 800;
    const int height = 600;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    if (!SDL_CreateWindowAndRenderer(
            "CPU Raytracer",
            width,
            height,
            SDL_WINDOW_RESIZABLE,
            &window,
            &renderer))
    {
        std::cerr << "SDL_CreateWindowAndRenderer failed: "
                  << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }

    SDL_Texture *texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height);

    if (!texture)
    {
        std::cerr << "SDL_CreateTexture failed: " << SDL_GetError() << "\n";
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    std::vector<std::uint32_t> pixels(width * height);

    Camera camera;

    render_raytrace_image(camera, pixels, width, height);

    SDL_UpdateTexture(
        texture,
        nullptr,
        pixels.data(),
        width * sizeof(std::uint32_t));

    bool running = true;

    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}