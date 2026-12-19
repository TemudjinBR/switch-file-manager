#pragma once
#include "rar_staging.h"
sfm::restore::Result restoreRar(const sfm::restore::fs::path& archive,
    const sfm::restore::fs::path& folder, const std::string& name,
    const char* suppliedPassword, sfm::restore::Count total,
    sfm::restore::Tick tick, sfm::restore::Show show, void* state);
