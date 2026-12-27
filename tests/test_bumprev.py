import os
from pathlib import Path
import subprocess
import sys
import tempfile
from datetime import date


def replace_all(text, old, new):
    return text.replace(old, new)


def increment_decimal(text):
    return str(int(text.strip()) + 1)


def expected_outputs(appname, version, revision, today):
    if not appname.endswith("_rev"):
        appname = appname + "_rev"

    displayed_name = replace_all(appname, "_rev", "")
    c_header = (
        "#define VERSION     " + str(version) + "\n"
        "#define REVISION    " + str(revision) + "\n"
        '#define DATE        "' + today + '"\n'
        '#define VERS        "' + displayed_name + " " + str(version) + "." + str(revision) + '"\n'
        '#define VSTRING     "' + displayed_name + " " + str(version) + "." + str(revision) + " (" + today + ')\\\\r\\\\n"\n'
        '#define VERSTAG     "\\\\0$VER: ' + displayed_name + " " + str(version) + "." + str(revision) + " (" + today + ')"\n'
    )
    asm_include = (
        "VERSION\t\tEQU\t" + str(version) + "\n"
        "REVISION\tEQU\t" + str(revision) + "\n\n"
        "DATE\tMACRO\n"
        "\t\tdc.b '" + today + "'\n"
        "\t\tENDM\n\n"
        "VERS\tMACRO\n"
        "\t\tdc.b '" + displayed_name + " " + str(version) + "." + str(revision) + "'\n"
        "\t\tENDM\n\n"
        "VSTRING\tMACRO\n"
        "\t\tdc.b '" + displayed_name + " " + str(version) + "." + str(revision) + " (" + today + ")',13,10,0\n"
        "\t\tENDM\n\n"
        "VERSTAG\tMACRO\n"
        "\t\tdc.b 0,'$VER: " + displayed_name + " " + str(version) + "." + str(revision) + " (" + today + ")',0\n"
        "\t\tENDM\n"
    )
    return c_header, asm_include


def run_case(binary, appname, version, initial_revision=None):
    with tempfile.TemporaryDirectory() as directory:
        os.chdir(directory)
        rev_name = appname if appname.endswith("_rev") else appname + "_rev"
        rev_file = Path(rev_name + ".rev")
        h_file = Path(rev_name + ".h")
        i_file = Path(rev_name + ".i")

        if initial_revision is not None:
            rev_file.write_text(initial_revision)

        result = subprocess.run(
            [binary, version, appname],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        if result.returncode != 0:
            raise AssertionError("command failed: " + result.stderr)

        if initial_revision is None:
            expected_revision = "1"
            expected_stdout = (
                'bumprev: creating new file "' + rev_name + '.rev"\n'
                "bumprev: bumped " + rev_name + " to revision 1\n"
            )
        else:
            expected_revision = increment_decimal(initial_revision)
            expected_stdout = (
                "bumprev: bumped " + rev_name + " to revision "
                + expected_revision + "\n"
            )

        if result.stdout != expected_stdout:
            raise AssertionError(
                "stdout mismatch:\nexpected=" + repr(expected_stdout)
                + "\nactual=" + repr(result.stdout)
            )
        if rev_file.read_text() != expected_revision:
            raise AssertionError("revision file mismatch")

        today = date.today().strftime("%d.%m.%Y")
        c_header, asm_include = expected_outputs(appname, version, expected_revision, today)
        if h_file.read_text() != c_header:
            raise AssertionError("C header mismatch")
        if i_file.read_text() != asm_include:
            raise AssertionError("assembly include mismatch")


def main():
    if len(sys.argv) != 2:
        raise SystemExit("usage: test_bumprev.py <binary>")

    binary = os.path.abspath(sys.argv[1])
    run_case(binary, "Editor", "1")
    run_case(binary, "Editor", "2", "41")
    run_case(binary, "Editor_rev", "3", "0")
    run_case(binary, "one_rev_two_rev", "4", "-3")
    run_case(binary, "MinusOne", "4", "-1")
    run_case(binary, "NegativeZero", "4", "-0")
    run_case(binary, "Underscores", "4", "1_000")
    run_case(binary, "Huge", "5", "999999999999999999999999999999")
    run_case(binary, "Leading", "6", " 00042 ")

    with tempfile.TemporaryDirectory() as directory:
        os.chdir(directory)
        result = subprocess.run(
            [binary],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        if result.returncode == 0:
            raise AssertionError("missing arguments unexpectedly succeeded")
        if not result.stderr.startswith("Usage: "):
            raise AssertionError("missing usage diagnostic")

    with tempfile.TemporaryDirectory() as directory:
        os.chdir(directory)
        Path("Invalid_rev.rev").write_text("not-an-integer\n")
        result = subprocess.run(
            [binary, "1", "Invalid"],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        if result.returncode == 0:
            raise AssertionError("invalid revision unexpectedly succeeded")
        if "invalid integer" not in result.stderr:
            raise AssertionError("missing invalid integer diagnostic")

    print("bumprev compatibility tests passed")


if __name__ == "__main__":
    main()
