#include "AssetManager.h"
#include <iostream>

sf::Texture& AssetManager::getTexture(const std::string& filepath) {
    auto it = textures.find(filepath);
    if (it != textures.end()) {
        return it->second;
    }
    
    sf::Texture texture;
    if (!texture.loadFromFile(filepath)) {
        std::cerr << "Warning: Failed to load texture from " << filepath << std::endl;
    } else {
        texture.setSmooth(true);
    }
    textures[filepath] = std::move(texture);
    return textures[filepath];
}
