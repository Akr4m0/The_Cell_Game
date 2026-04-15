#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <string>
#include <memory>
#include <stdexcept>
#include <filesystem>
#include <type_traits>

template <typename Resource, typename Identifier>
class ResourceManager {
public:
    void load(Identifier id, const std::filesystem::path& filename) {
        auto resource = std::make_unique<Resource>();
        if constexpr (std::is_same_v<Resource, sf::Font>) {
            if (!resource->openFromFile(filename))
                throw std::runtime_error("ResourceManager: Failed to load " + filename.string());
        } else {
            if (!resource->loadFromFile(filename))
                throw std::runtime_error("ResourceManager: Failed to load " + filename.string());
        }
        mResourceMap.insert(std::make_pair(id, std::move(resource)));
    }

    Resource& get(Identifier id) {
        auto found = mResourceMap.find(id);
        if (found == mResourceMap.end())
            throw std::runtime_error("ResourceManager: Resource not found");
        return *found->second;
    }

    const Resource& get(Identifier id) const {
        auto found = mResourceMap.find(id);
        if (found == mResourceMap.end())
            throw std::runtime_error("ResourceManager: Resource not found");
        return *found->second;
    }

private:
    std::map<Identifier, std::unique_ptr<Resource>> mResourceMap;
};

enum class FontID { Main };
enum class TextureID { Player, Nutrient, Background };
