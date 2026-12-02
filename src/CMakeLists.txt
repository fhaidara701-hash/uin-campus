add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    note.cpp
    ue.cpp
    etudiant.cpp
)

target_include_directories(uincampus_core PUBLIC "${PROJECT_SOURCE_DIR}/include")
target_compile_definitions(uincampus_core PRIVATE UIN_VERSION="0.1.0")
target_compile_options(uincampus_core PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall;-Wextra;-Wpedantic>
)

if(UIN_ACTIVER_SANITIZERS)
    target_compile_options(uincampus_core PRIVATE -fsanitize=address,undefined)
    target_link_options(uincampus_core PUBLIC -fsanitize=address,undefined)
endif()
