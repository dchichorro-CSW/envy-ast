################################################################################
# unpack_third_party.cmake — the vendored dependencies.
#
# They are committed as one archive, Release/third_party.zip, rather than as a
# source tree. Configuring unpacks it into Development/third_party/ the first
# time, and again whenever the archive changes. The prebuilt Clang/LLVM is not
# in it and is placed in Development/third_party/clang/ separately.
#
# Included by Development/cli/CMakeLists.txt and Development/gui/CMakeLists.txt
# once MIND_THE_AST_REPO_ROOT is set.
################################################################################

set(MIND_THE_AST_THIRD_PARTY_ZIP   "${MIND_THE_AST_REPO_ROOT}/Release/third_party.zip")
set(MIND_THE_AST_THIRD_PARTY_STAMP "${MIND_THE_AST_REPO_ROOT}/Development/third_party/.unpacked")

if(NOT EXISTS "${MIND_THE_AST_THIRD_PARTY_ZIP}")
    message(FATAL_ERROR "The vendored dependencies are missing: expected\n  ${MIND_THE_AST_THIRD_PARTY_ZIP}")
endif()

file(SHA256 "${MIND_THE_AST_THIRD_PARTY_ZIP}" mind_the_ast_zip_hash)

set(mind_the_ast_unpacked_hash "")
if(EXISTS "${MIND_THE_AST_THIRD_PARTY_STAMP}")
    file(READ "${MIND_THE_AST_THIRD_PARTY_STAMP}" mind_the_ast_unpacked_hash)
    string(STRIP "${mind_the_ast_unpacked_hash}" mind_the_ast_unpacked_hash)
endif()

if(NOT mind_the_ast_unpacked_hash STREQUAL mind_the_ast_zip_hash)
    message(STATUS "mind-the-ast: unpacking Release/third_party.zip into Development/third_party/")
    file(ARCHIVE_EXTRACT INPUT "${MIND_THE_AST_THIRD_PARTY_ZIP}" DESTINATION "${MIND_THE_AST_REPO_ROOT}/Development")
    file(WRITE "${MIND_THE_AST_THIRD_PARTY_STAMP}" "${mind_the_ast_zip_hash}\n")
endif()

# A changed archive re-runs the configure step, and so the unpack.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${MIND_THE_AST_THIRD_PARTY_ZIP}")
