# Core library target. Phase 0 ships only version(); later phases add
# graph/, scheduler/, executor/, channel/ sources here.
add_library(dag
  version.cpp)

target_include_directories(dag
  PUBLIC ${CMAKE_SOURCE_DIR}/include)

target_compile_definitions(dag
  PRIVATE DAG_VERSION_STRING="${PROJECT_VERSION}")

target_link_libraries(dag
  PRIVATE dag_warnings)

# Namespaced alias so consumers link `dag::dag`.
add_library(dag::dag ALIAS dag)
