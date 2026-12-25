#!/usr/bin/env python3
"""Run ProDG's ngccc driver safely from parallel build jobs.

ngccc writes intermediates with clock-derived names to the current directory (or
%TMP%) and dependency files to the current directory under the source's stem, so
concurrent jobs can overwrite each other's files. It also occasionally hangs under
wibo. Each run therefore gets a timeout (retried once) and a private working
directory holding symlinks to the project's top-level entries, which keeps relative
paths, and so __FILE__, as given.

    prodg_cc.py --dir <compiler dir> [--wrapper <wibo>] [--depfile <out.d>]
        -o <object> -- <ngccc args>
"""

import argparse
import os
import signal
import subprocess
import sys
import tempfile
from pathlib import Path

TIMEOUT_SECONDS = 60
ATTEMPTS = 2


def write_depfile(text: str, target: Path, depfile: Path) -> None:
    """Name the real object as the target; ngccc names one after the source."""
    _, dependencies = text.replace("\r\n", "\n").split(":", 1)
    depfile.write_text(f"{target}:{dependencies}")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--dir", type=Path, required=True)
    parser.add_argument("--wrapper", type=Path)
    parser.add_argument("--depfile", type=Path)
    parser.add_argument("-o", dest="output", type=Path, required=True)
    parser.add_argument("args", nargs="+")
    args = parser.parse_args()

    compiler_dir = args.dir.resolve()
    wrapper = [str(args.wrapper.resolve())] if args.wrapper else []
    output = args.output.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    depfile = args.depfile.resolve() if args.depfile else None
    dep_flags = ["-MMD"] if depfile else []

    for _ in range(ATTEMPTS):
        with tempfile.TemporaryDirectory(prefix="prodg-", dir=output.parent) as tmp:
            for entry in Path.cwd().iterdir():
                (Path(tmp) / entry.name).symlink_to(entry)
            scratch = Path(tmp) / ".prodg"
            scratch.mkdir()
            obj = scratch / output.name
            env = {**os.environ, "SN_NGC_PATH": str(compiler_dir), "TMP": str(scratch), "TEMP": str(scratch)}
            process = subprocess.Popen(
                [*wrapper, str(compiler_dir / "ngccc.exe"), *dep_flags, *args.args, "-c", "-o", str(obj)],
                cwd=tmp,
                env=env,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                start_new_session=True,
            )
            try:
                log, _ = process.communicate(timeout=TIMEOUT_SECONDS)
            except subprocess.TimeoutExpired:
                os.killpg(process.pid, signal.SIGKILL)
                process.communicate()
                continue
            sys.stderr.write(log.decode(errors="replace"))
            if process.returncode != 0:
                return process.returncode
            if not obj.is_file():
                print(f"prodg_cc: ngccc exited 0 but wrote no object for {args.output}", file=sys.stderr)
                return 1
            if depfile:
                # ngccc puts the file beside the object, or in the working directory.
                generated = [f for d in (scratch, Path(tmp)) for f in d.glob("*.d") if not f.is_symlink()]
                if len(generated) != 1:
                    print(f"prodg_cc: expected one dependency file for {args.output}, found {len(generated)}", file=sys.stderr)
                    return 1
                write_depfile(generated[0].read_text(), args.output, depfile)
            os.replace(obj, output)
            return 0
    print(f"prodg_cc: ngccc hung {ATTEMPTS} times ({TIMEOUT_SECONDS}s each) for {args.output}", file=sys.stderr)
    return 1


if __name__ == "__main__":
    sys.exit(main())
