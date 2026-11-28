/* Automatically generated code. */

#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace algo {

// Concept : un extracteur capable de fournir l'octet à la profondeur `depth`
// (retourne std::nullopt si l'objet n'a plus d'octets à comparer).
template <typename T, typename Extractor>
concept ByteProjector = requires(const T& item, std::size_t depth, Extractor ext) {
    { ext(item, depth) } -> std::convertible_to<std::optional<std::uint8_t>>;
};

template <typename T, typename Extractor>
requires ByteProjector<T, Extractor>
void radix_bitmask_sort(std::span<T> data, Extractor projector, std::size_t depth = 0, std::size_t max_depth = 256) {
    // Arrêt anticipé : singleton, liste vide ou profondeur maximale atteinte
    if (data.size() <= 1 || depth >= max_depth) {
        return;
    }

    // 32 octets : masque des 256 seaux actifs (4 x 64 bits)
    std::array<std::uint64_t, 4> active_mask{};
    // 1 Ko : compteurs d'occurrences (index 0 réservé aux objets déjà terminés)
    std::array<std::uint32_t, 257> count{};
    std::vector<std::uint16_t> item_bucket(data.size());

    // 1. Passe de comptage et allumage des bits de position
    for (std::size_t i = 0; i < data.size(); ++i) {
        auto byte_opt = projector(data[i], depth);
        if (!byte_opt.has_value()) {
            item_bucket[i] = 0; // Fin de clé : passe devant les clés plus longues
            count[0]++;
        } else {
            std::uint8_t b = *byte_opt;
            item_bucket[i] = static_cast<std::uint16_t>(b) + 1;
            count[b + 1]++;
            active_mask[b >> 6] |= (1ULL << (b & 63));
        }
    }

    // 2. Calcul des offsets uniquement sur les seaux actifs (saut des vides par bitmask)
    std::array<std::uint32_t, 257> offsets{};
    std::uint32_t current_offset = count[0]; // Les clés terminées occupent [0, count[0])

    for (std::size_t block = 0; block < 4; ++block) {
        std::uint64_t mask = active_mask[block];
        while (mask != 0) {
            int bit = std::countr_zero(mask);
            std::size_t b = (block << 6) | static_cast<std::size_t>(bit);
            offsets[b + 1] = current_offset;
            current_offset += count[b + 1];
            mask &= (mask - 1); // Éteint le bit de poids faible traité
        }
    }

    // 3. Réorganisation dans le tampon auxiliaire
    std::vector<T> buffer(data.size());
    std::uint32_t finished_cursor = 0;
    auto write_pos = offsets;

    for (std::size_t i = 0; i < data.size(); ++i) {
        std::uint16_t bucket = item_bucket[i];
        if (bucket == 0) {
            buffer[finished_cursor++] = std::move(data[i]);
        } else {
            buffer[write_pos[bucket]++] = std::move(data[i]);
        }
    }

    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = std::move(buffer[i]);
    }

    // 4. Récursion uniquement sur les sous-listes actives de taille > 1
    for (std::size_t block = 0; block < 4; ++block) {
        std::uint64_t mask = active_mask[block];
        while (mask != 0) {
            int bit = std::countr_zero(mask);
            std::size_t b = (block << 6) | static_cast<std::size_t>(bit);
            std::uint32_t sub_size = count[b + 1];
            if (sub_size > 1) {
                radix_bitmask_sort(data.subspan(offsets[b + 1], sub_size), projector, depth + 1, max_depth);
            }
            mask &= (mask - 1);
        }
    }
}

} // namespace algo
