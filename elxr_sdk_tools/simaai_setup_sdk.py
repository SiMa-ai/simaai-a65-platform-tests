"""
Copyright (c) 2025 SiMa Techonlofies, Inc.

SPDX-License-Identifier: Apache-2.0
"""

import apt
import sys
import subprocess
import os
import fnmatch
import glob

def usage():
    print("Usage: python3 simaai_setup_sdk.py <platform> <palette-version> <libc-version> <whitelist>")
    print("where:")
    print("\tplatform        = SiMa.ai platform name e.g. modalix")
    print("\tpalette-version = SiMa.ai palette package version string e.g. 2.0.0*")
    print("\tlibc-version    = Version string of libc headers e.g. 6.1.22-modalix-485")
    print("\twhitelist       = Comma separated list of additional packages e.g. libgrpc-dev,protobuf-compiler-grpc")

def main(pkg_name, version, libc_ver, dldir, installdir):
    #packages that are to be ignored
    blacklist = {
                'm4-mla-modalix:armhf': '',
                'm4-mla-davinci:armhf': '',
                'c++-compiler:arm64': '',
                'cvu-sw:arc': '',
                'binutils:arm64': '',
                'g++:arm64': '',
                'gcc:arm64': '',
                'smifb3-modalix': '',
                'smifb3-davinci': '',
                'simaai-pcie-drv-modalix': '',
                'simaai-pcie-drv-davinci': '',
                'lttng-modules-modalix': '',
                'lttng-modules-davinci': ''
                }

    def get_build_depends_list(deb_file_path):
        """ Extracts the list of packages
            from 'Build-Depends' tag of the
            debian info
        """

        # Run the dpkg-deb -I command
        result = subprocess.run(
            ["dpkg-deb", "-I", deb_file_path],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True
        )

        if result.returncode != 0:
            raise RuntimeError(f"dpkg-deb failed: {result.stderr}")

        formatted_line = ""

        for line in result.stdout.splitlines():
            if line.startswith(' '):
                formatted_line += '#' + line.strip()
            elif line.startswith('\t'):
                formatted_line += ' ' + line.strip()

        k, s, val = formatted_line.partition("#Build-Depends:")
        if val:
            dep_str = val.strip().split("#")[0]
            dep_list = [d.strip() for d in dep_str.split(",")]
            return dep_list

        return []


    def get_candidate(pkgname, v):
        """ Find the package name pkgname with
            specific version v
        """

        if pkgname not in cache:
            return None

        pkg = cache[pkgname]
        for c in pkg.versions:
            if fnmatch.fnmatch(c.version, v):
                return c
        #if no matching version found, return the default candidate
        return pkg.candidate


    def collect_rdeps(candidate, recursive):
        """ Collect the runtime dependencies
            of the package and add them to the graph
        """

        if candidate == None:
            return

        for dep_list in candidate.get_dependencies("Depends"):
            for dep in dep_list:
                if ":" not in dep.name:
                    name = f"{dep.name}:arm64"
                else:
                    name = f"{dep.name}"

                dep_str = str(dep)
                if "=" in dep_str:
                    ver = dep_str.split("=")[1]
                    ver = ver.strip()
                else:
                    ver = ""

                if name in blacklist:
                    continue

                if name in graph:
                    continue

                graph[name] = ver
                if recursive:
                    collect_rdeps(get_candidate(name, ver), recursive)


    def download(uri, dlname):
        """ Downloads the package
        """

        cmd = ["wget", uri, "-O", dlname]
        ret = subprocess.run(cmd, capture_output=True, text=True, check=True)
        if ret.returncode != 0:
            print(f"Error while downloading OSS package {dlname}:\n{ret.stderr}")
            return


    def collect_bdeps(candidate, name):
        """ Collect the buildtime dependenices
        """

        if candidate == None:
            return

        dlname = dldir + "/" + name + ".deb"
        #need to download the package first to
        # run dpkg-deb to find build dependencies
        download(candidate.uri, dlname)

        bdep_list = get_build_depends_list(dlname)

        if bdep_list:
            for bdep in bdep_list:
                if not bdep:
                    continue
                if bdep in graph or bdep in shadow or bdep in blacklist:
                    continue
                ver = ""
                shadow[bdep] = ver
                collect_bdeps(get_candidate(bdep, ver), bdep)


    def extract(filename):
        """ Extract the package
        """

        cmd = ["dpkg-deb", "-x", dldir + "/" + filename, installdir]
        ret = subprocess.run(cmd, capture_output=True, text=True, check=True)
        if ret.returncode != 0:
            print(f"Error while extracting OSS package {filename}:\n{ret.stderr}")
            return

    def tweak_conf(files, old, new):
        for f in glob.glob(files):
            with open(f, "rt") as rf:
                data = rf.read()
                data = data.replace(old, new)
            with open(f, "wt") as wf:
                wf.write(data)

    def process_whitelist():
        for item in whitelist:
            if item in graph:
                continue

            graph[item] = ""
            c = get_candidate(item,"")
            if c is not None:
                collect_rdeps(c, True)

    print("Updating cache...")
    cache = apt.Cache()
    cache.update()
    cache.open(None)

    if pkg_name not in cache:
        print(f"Package {pkg_name} not found!")
        return

    c_palette = get_candidate(pkg_name, version)
    print(f"Using {pkg_name} = {c_palette.version}")

    graph = {}
    #first get all rdeps of palette only
    collect_rdeps(c_palette, False)

    #need a shadow copy to iterate over
    shadow = graph.copy()

    print("Collecting runtime dependencies...")
    for name, ver in shadow.items():
        collect_rdeps(get_candidate(name, ver), True)

    process_whitelist()
    #fix linux-libc-dev version
    graph['linux-libc-dev:arm64'] = libc_ver

    shadow.clear()
    os.makedirs(dldir, exist_ok=True)

    print("Collecting buildtime dependencies...")
    for name, ver in graph.items():
        collect_bdeps(get_candidate(name, ver), name)

    full = graph.copy()
    full.update(shadow)
    graph.clear()

    for name, ver in shadow.items():
        collect_rdeps(get_candidate(name, ver), True)

    full.update(graph)

    for name, ver in graph.items():
        c = get_candidate(name, ver)
        if c is not None:
            download(c.uri, dldir + "/" + name + ".deb")

    os.makedirs(installdir, exist_ok=True)

    print("Setting up sysroot...")
    for filename in os.listdir(dldir):
        if os.path.isfile(os.path.join(dldir, filename)):
            if filename.endswith(".deb"):
                extract(filename)

    pcpath = f"usr/lib/aarch64-linux-gnu/pkgconfig/"
    tweak_conf(installdir + "/" + pcpath + "*.pc", "=/usr", "=" + installdir + "/usr")

    cmakeconfpath = f"usr/lib/aarch64-linux-gnu/cmake/"
    tweak_conf(installdir + "/" + cmakeconfpath + "*/*.cmake", "/usr", installdir + "/usr")

    print("SDK deployment completed!")

if __name__ == "__main__":
    if len(sys.argv) < 4:
        usage()
        sys.exit(1)

    platform = sys.argv[1]
    palette_ver = sys.argv[2]
    libc_ver = sys.argv[3]

    if platform != "modalix" and platform != "davinci":
        usage()
        sys.exit(1)

    if len(sys.argv) > 4:
        whitelist = [item.strip() + ":arm64" for item in sys.argv[4].split(',')]
    else:
        whitelist = []

    pkg_name = f"simaai-palette-{platform}:arm64"
    installdir = f"/opt/toolchain/aarch64/{platform}"
    dldir = f"/tmp/{platform}"

    main(pkg_name, palette_ver, libc_ver, dldir, installdir)
