#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

class AssetManager {
private:
    std::unordered_map<std::string, sf::Texture> textures;
public:
    sf::Texture& getTexture(const std::string& filepath);
};
