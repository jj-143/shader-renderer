include(ExternalProject)

add_dependencies(${PROJECT_NAME} assimp)
target_link_libraries(${PROJECT_NAME} assimp)

ExternalProject_Add(assimp
  GIT_REPOSITORY https://github.com/assimp/assimp
  GIT_TAG v6.0.2
  GIT_SHALLOW ON
  UPDATE_COMMAND ""
  CMAKE_ARGS  "-DASSIMP_BUILD_ZLIB=ON" "-DASSIMP_BUILD_MINIZIP=ON" "-DCMAKE_BUILD_TYPE=Release" -DCMAKE_CXX_FLAGS=-Wno-array-bounds
  BUILD_BYPRODUCTS ${STAGED_INSTALL_PREFIX}/lib
  INSTALL_COMMAND ${CMAKE_COMMAND} -E copy_directory <BINARY_DIR>/lib ${STAGED_INSTALL_PREFIX}/lib
  COMMAND ${CMAKE_COMMAND} -E copy_directory <BINARY_DIR>/bin ${STAGED_INSTALL_PREFIX}/lib
  COMMAND ${CMAKE_COMMAND} -E copy_directory <SOURCE_DIR>/include ${STAGED_INSTALL_PREFIX}/include
  COMMAND ${CMAKE_COMMAND} -E copy_directory <BINARY_DIR>/include ${STAGED_INSTALL_PREFIX}/include
)
