find_path(ONNXRUNTIME_INCLUDE onnxruntime_cxx_api.h PATH_SUFFIXES onnxruntime onnxruntime/core/session REQUIRED)
find_library(ONNXRUNTIME_LIBRARY onnxruntime REQUIRED)

# What the service, the vector builder and the tests share.
add_library(search STATIC
    engine.cpp engine.h
    model.cpp model.h
    ranking.cpp ranking.h
    tokenizer.cpp tokenizer.h
    topics.cpp topics.h
    vectors.cpp vectors.h
    words.cpp words.h
)
target_include_directories(search PUBLIC ${CMAKE_CURRENT_SOURCE_DIR} PRIVATE ${ONNXRUNTIME_INCLUDE})
target_compile_definitions(search PUBLIC QT_NO_KEYWORDS)
target_link_libraries(search PUBLIC Qt6::Core PRIVATE ${ONNXRUNTIME_LIBRARY})
# The compiler only turns the sums over the vectors into vector instructions
# at this level.
set_source_files_properties(vectors.cpp PROPERTIES COMPILE_OPTIONS -O3)

qt_add_executable(onyz-search main.cpp service.cpp service.h lockdown.cpp lockdown.h)
target_compile_definitions(onyz-search PRIVATE ONYZ_HELP_DATA="${ONYZ_HELP_DATA}")
target_link_libraries(onyz-search PRIVATE search Qt6::DBus PkgConfig::SECCOMP)
install(TARGETS onyz-search RUNTIME DESTINATION ${CMAKE_INSTALL_PREFIX}/libexec/onyz)

qt_add_executable(build-vectors build-vectors.cpp)
target_link_libraries(build-vectors PRIVATE search)

configure_file(${PROJECT_SOURCE_DIR}/data/org.onyz.Search1.service.in org.onyz.Search1.service @ONLY)
configure_file(${PROJECT_SOURCE_DIR}/data/onyz-search.service.in onyz-search.service @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.onyz.Search1.service DESTINATION ${CMAKE_INSTALL_DATADIR}/dbus-1/services)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/onyz-search.service DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/systemd/user)

# The topics, the vectors, and a check of the guides.
set(tools ${PROJECT_SOURCE_DIR}/tools)
set(data ${PROJECT_SOURCE_DIR}/data)
set(share ${PROJECT_BINARY_DIR}/share)
set(showme)
set(showme_file)
if(EXISTS ${data}/showme.json)
    set(showme_file ${data}/showme.json)
    set(showme --showme ${showme_file})
    install(FILES ${data}/showme.json DESTINATION ${ONYZ_HELP_DATA})
endif()
file(GLOB_RECURSE articles CONFIGURE_DEPENDS ${ONYZ_HELP_GUIDES}/*.md ${ONYZ_HELP_GUIDES}/*.mdx)
if(NOT articles)
    message(FATAL_ERROR "No guides in ${ONYZ_HELP_GUIDES}. debian/rules unpacks them from guides.tar.xz.")
endif()

add_custom_command(OUTPUT ${share}/guides.stamp
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${share}/guides
    COMMAND ${Python3_EXECUTABLE} -B ${tools}/guides.py ${ONYZ_HELP_GUIDES} ${share}/guides
    COMMAND ${CMAKE_COMMAND} -E touch ${share}/guides.stamp
    DEPENDS ${tools}/guides.py ${tools}/topics.py ${articles} VERBATIM)
add_custom_command(OUTPUT ${PROJECT_BINARY_DIR}/topics.json
    COMMAND ${Python3_EXECUTABLE} -B ${tools}/topics.py ${ONYZ_HELP_PAGES} ${ONYZ_HELP_GUIDES} > ${PROJECT_BINARY_DIR}/topics.json.part
    COMMAND ${CMAKE_COMMAND} -E rename ${PROJECT_BINARY_DIR}/topics.json.part ${PROJECT_BINARY_DIR}/topics.json
    DEPENDS ${tools}/topics.py ${ONYZ_HELP_PAGES} ${articles} VERBATIM)
add_custom_command(OUTPUT ${share}/topics/en.json.z ${PROJECT_BINARY_DIR}/passages.json
    COMMAND ${Python3_EXECUTABLE} -B ${tools}/answers.py --topics ${PROJECT_BINARY_DIR}/topics.json --guides ${ONYZ_HELP_GUIDES}
        --phrasings ${data}/phrasings.txt --apps ${data}/apps.txt ${showme}
        --out ${share}/topics --passages ${PROJECT_BINARY_DIR}/passages.json
    DEPENDS ${tools}/answers.py ${tools}/guides.py ${PROJECT_BINARY_DIR}/topics.json ${data}/phrasings.txt ${data}/apps.txt
        ${showme_file} VERBATIM)
add_custom_command(OUTPUT ${share}/vectors/en.bin
    COMMAND ${CMAKE_COMMAND} -E make_directory ${share}/vectors
    COMMAND build-vectors ${PROJECT_BINARY_DIR}/passages.json ${ONYZ_HELP_MODEL} ${share}/vectors/en.bin
    DEPENDS build-vectors ${PROJECT_BINARY_DIR}/passages.json
        ${ONYZ_HELP_MODEL}/model_quantized.onnx ${ONYZ_HELP_MODEL}/vocab.txt VERBATIM)
# The tests ask the service with the data as it will be installed.
file(MAKE_DIRECTORY ${share})
file(CREATE_LINK ${ONYZ_HELP_MODEL} ${share}/model SYMBOLIC)
add_custom_target(answers ALL DEPENDS ${share}/guides.stamp ${share}/topics/en.json.z ${share}/vectors/en.bin)

install(DIRECTORY ${share}/topics ${share}/vectors DESTINATION ${ONYZ_HELP_DATA})
# Help reads the articles as they were written, and cleans them as it goes. The
# copies guides.py makes stay here: they stop the build on what Help can't show.
install(DIRECTORY ${ONYZ_HELP_GUIDES}/ DESTINATION ${ONYZ_HELP_DATA}/guides FILES_MATCHING PATTERN "*.md" PATTERN "*.mdx")
install(FILES ${ONYZ_HELP_MODEL}/model_quantized.onnx ${ONYZ_HELP_MODEL}/vocab.txt DESTINATION ${ONYZ_HELP_DATA}/model)
