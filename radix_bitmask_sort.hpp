/* Automatically generated code. */
/* Tested code with

1)
{ 90, "Meandyou" },
{ 90, "Meandme" },
{ 100, "Toi" },
{ 100, "Moi" }

2)
{ 90, "Meandyou" },
{ 90, "You" },
{ 90, "Meandme" },
{ 100, "Toi" },
{ 100, "Moi" }

*/

#pragma once

#include <array>
#include <bit>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace algo {

template <typename T, typename Extractor>
concept ByteProjector = requires(const T& item, std::size_t depth, Extractor ext) {
    { ext(item, depth) } -> std::convertible_to<std::optional<std::uint8_t>>;
};

template <typename T, typename Extractor>
requires ByteProjector<T, Extractor>
void radix_bitmask_sort(std::span<T> data, Extractor projector, std::size_t depth = 0, std::size_t max_depth = 256) {
    if (data.size() <= 1 || depth >= max_depth) {
        return;
    }

    // 32 octets : masque des 256 seaux actifs (4 x 64 bits)
    std::array<std::uint64_t, 4> active_mask{};
    // Seau 0 = objets dont la clé est terminée ; Seaux 1..256 = octets 0..255
    // Chaque seau stocke directement les indices des objets chaînés côte à côte
    std::array<std::vector<std::size_t>, 257> buckets{};

    // 1. On range chaque objet (via son indice) dans le seau de son octet courant
    for (std::size_t i = 0; i < data.size(); ++i) {
        auto byte_opt = projector(data[i], depth);
        if (!byte_opt.has_value()) {
            buckets[0].push_back(i);
        } else {
            std::uint8_t b = *byte_opt;
            buckets[static_cast<std::size_t>(b) + 1].push_back(i);
            active_mask[b >> 6] |= (1ULL << (b & 63));
        }
    }

    // 2. Reconstruction de la liste avec les objets chaînés côte à côte par seau actif
    std::vector<T> sorted_buffer;
    sorted_buffer.reserve(data.size());

    // D'abord les objets terminés (seau 0)
    for (std::size_t idx : buckets[0]) {
        sorted_buffer.push_back(std::move(data[idx]));
    }

    // Puis uniquement les seaux actifs grâce au bitmask (saut instantané des vides)
    struct SubRange {
        std::size_t offset;
        std::size_t count;
    };
    std::vector<SubRange> sub_ranges;

    for (std::size_t block = 0; block < 4; ++block) {
        std::uint64_t mask = active_mask[block];
        while (mask != 0) {
            int bit = std::countr_zero(mask);
            std::size_t b = (block << 6) | static_cast<std::size_t>(bit);
            auto& bucket = buckets[b + 1];

            std::size_t start = sorted_buffer.size();
            for (std::size_t idx : bucket) {
                sorted_buffer.push_back(std::move(data[idx]));
            }
            if (bucket.size() > 1) {
                sub_ranges.push_back({start, bucket.size()});
            }

            mask &= (mask - 1);
        }
    }

    // 3. Copie dans data et récursion uniquement sur les sous-listes de taille > 1
    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = std::move(sorted_buffer[i]);
    }

    for (const auto& range : sub_ranges) {
        radix_bitmask_sort(data.subspan(range.offset, range.count), projector, depth + 1, max_depth);
    }
}

} // namespace algo
