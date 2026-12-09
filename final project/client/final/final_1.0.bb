SUMMARY = "Final"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

SRC_URI = "file://final.cpp"

S = "${WORKDIR}"

do_compile() {
    ${CXX} ${CXXFLAGS} ${LDFLAGS} final.cpp -o final
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 final ${D}${bindir}/
}
