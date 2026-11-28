#include "radix_bitmask_sort.hpp"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <string>
#include <vector>

struct Morceau {
    std::uint8_t bpm;
    std::string titre;
};

int main() {
    // Exemple 1 : Tri de chaînes de caractères
    std::vector<std::string> mots = {
        "asteroide", "atome", "cosmogonie", "coeur", "clarinette", "algorithme", "arbre"
    };

    auto string_projector = [](const std::string& s, std::size_t depth) -> std::optional<std::uint8_t> {
        if (depth >= s.size()) return std::nullopt;
        return static_cast<std::uint8_t>(s[depth]);
    };

    algo::radix_bitmask_sort<std::string>(mots, string_projector);

    std::cout << "Mots tries :\n";
    for (const auto& m : mots) std::cout << " - " << m << '\n';

    // Exemple 2 : Tri d'objets métiers (d'abord par BPM, puis par titre)
    std::vector<Morceau> playlist = {
        {120, "L'Envol"},
        {90,  "Coeur noir"},
        {90,  "Atome"},
        {110, "Dragon"}
    };

    auto morceau_projector = [](const Morceau& m, std::size_t depth) -> std::optional<std::uint8_t> {
        if (depth == 0) return m.bpm;
        std::size_t char_idx = depth - 1;
        if (char_idx >= m.titre.size()) return std::nullopt;
        return static_cast<std::uint8_t>(m.titre[char_idx]);
    };

    algo::radix_bitmask_sort<Morceau>(playlist, morceau_projector);

    std::cout << "\nPlaylist triee (BPM puis Titre) :\n";
    for (const auto& p : playlist) {
        std::cout << " - [" << static_cast<int>(p.bpm) << " BPM] " << p.titre << '\n';
    }

    return 0;
}
