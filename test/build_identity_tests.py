"""Verify the real build script in tiny temporary Git repositories."""
from pathlib import Path
import os
import runpy
import subprocess
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[1] / "tools/identify_build.py"
BUILD = SCRIPT.parents[1] / "build"


class IdentityTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(dir=BUILD)
        self.root = Path(self.tmp.name)
        self.previous = Path.cwd()
        os.chdir(self.root)
        (self.root / "Software/src/devboard/utils").mkdir(parents=True)
        (self.root / "Software/main.cpp").write_text("int example = 1;\n")
        (self.root / ".gitignore").write_text("Software/src/devboard/utils/version_autogen.h\n")

    def tearDown(self):
        os.chdir(self.previous)
        self.tmp.cleanup()

    def git(self, *args):
        return subprocess.check_output(["git", *args], stderr=subprocess.DEVNULL).decode().strip()

    def initialize(self):
        self.git("init", "-q")
        self.git("config", "user.name", "Test")
        self.git("config", "user.email", "test@example.invalid")
        self.git("add", ".")
        self.git("commit", "-qm", "Initial")

    def generate(self):
        runpy.run_path(str(SCRIPT), init_globals={"Import": lambda _: None})
        return Path("Software/src/devboard/utils/version_autogen.h").read_text()

    def test_no_release_tag_still_records_commit(self):
        self.initialize()
        header = self.generate()
        self.assertIn('GIT_SHORT_SHA "'+self.git("rev-parse", "--short=7", "HEAD")+'"', header)
        self.assertNotIn("BUILD_DIRTY", header)
        self.assertIn("BUILD_SOURCE_ID", header)

    def test_dirty_source_and_new_headers_have_distinct_fingerprints(self):
        self.initialize()
        original = self.generate()
        Path("Software/main.cpp").write_text("int example = 2;\n")
        modified = self.generate()
        self.assertIn("BUILD_DIRTY", modified)
        self.assertNotEqual(original, modified)
        Path("Software/new.h").write_text("#pragma once\n")
        self.assertNotEqual(modified, self.generate())

    def test_archives_without_git_are_identifiable(self):
        header = self.generate()
        self.assertIn("BUILD_SOURCE_ID", header)
        self.assertNotIn("GIT_SHA", header)

    def test_exact_tags_and_repeated_generation_remain_stable(self):
        self.initialize()
        self.git("tag", "v1.2.3")
        header = self.generate()
        self.assertIn('GIT_TAG "v1.2.3"', header)
        self.assertEqual(header, self.generate())


if __name__ == "__main__":
    unittest.main()
