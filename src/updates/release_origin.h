#pragma once

// Origem unica das Releases utilizadas no aplicativo.
// Nenhuma mudanca de destino e autorizada sem homologacao e revisao
// dos testes de manifesto/URL. O repositorio privado atual nao e
// uma distribuicao publica de binarios.
namespace sfm::updates {
inline constexpr char kGithubReleasesApi[] =
    "https://api.github.com/repos/TemudjinBR/switch-file-manager/releases";
inline constexpr char kGithubDownloadsBase[] =
    "https://github.com/TemudjinBR/switch-file-manager/releases/download/";
} // namespace sfm::updates
