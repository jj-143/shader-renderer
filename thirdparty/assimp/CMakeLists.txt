include(ExternalProject)

add_dependencies(${PROJECT_NAME} assimp)
target_link_libraries(${PROJECT_NAME} assimp zlibstatic)

set(assimp_args
  -DCMAKE_BUILD_TYPE=Release
  -DBUILD_SHARED_LIBS=OFF

  -DASSIMP_BUILD_FBX_IMPORTER=ON
  -DASSIMP_BUILD_GLTF_IMPORTER=ON

  -DASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT=OFF
  -DASSIMP_NO_EXPORT=ON

  -DASSIMP_BUILD_ZLIB=ON
  -DASSIMP_BUILD_MINIZIP=ON
  -DASSIMP_BUILD_TESTS=OFF
  -DCMAKE_CXX_FLAGS=-Wno-array-bounds

  -DCMAKE_INSTALL_PREFIX=${STAGED_INSTALL_PREFIX}
)

ExternalProject_Add(assimp
  GIT_REPOSITORY https://github.com/assimp/assimp
  GIT_TAG v6.0.2
  GIT_SHALLOW ON
  UPDATE_COMMAND ""
  CMAKE_ARGS ${assimp_args}
  INSTALL_COMMAND ${CMAKE_COMMAND} --build <BINARY_DIR> --target install
)
