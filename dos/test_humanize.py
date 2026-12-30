"""Regressions for lexical rewriting and BCC's identifier significance limit."""
import json
import unittest
from pathlib import Path
from humanize import HERE, rewrite, code_tokens


class PresentationTests(unittest.TestCase):
    def test_literals_comments_and_preprocessor_literals_survive(self):
        source = ('/* d03_0000 */\n#define OWNER d03_0000\n'
                  '#define LABEL "d03_0000"\nchar *d03_0000 = "d03_0000";\n')
        expected = ('/* d03_0000 */\n#define OWNER module_record\n'
                    '#define LABEL "d03_0000"\nchar *module_record = "d03_0000";\n')
        self.assertEqual(rewrite(source, {'d03_0000': 'module_record'}), expected)

    def test_identifiers_are_tokens_not_substrings(self):
        self.assertEqual(rewrite('d03_0000 d03_0000_extra', {'d03_0000': 'module_record'}),
                         'module_record d03_0000_extra')

    def test_comments_cannot_hide_operation_changes(self):
        self.assertEqual(code_tokens('int x; /* +0x00 */'), code_tokens('int x;'))
        self.assertNotEqual(code_tokens('x += 1;'), code_tokens('x -= 1;'))

    def test_all_manifest_names_fit_borland(self):
        names = [r['name'] for r in json.loads((HERE / 'names.json').read_text()).values()]
        self.assertTrue(all(len(n) <= 30 for n in names))
        self.assertEqual(len(names), len(set(n[:31] for n in names)))


class FunctionDiffExitTests(unittest.TestCase):
    def run_diff(self, candidate, include_symbol=True):
        import contextlib
        import io
        from types import SimpleNamespace
        from unittest.mock import patch
        import fdiff
        import wholedll
        image = lambda byte: SimpleNamespace(segs=[{}, {'size': 1, 'data': byte}], rels=[])
        project = SimpleNamespace(objects=[{'code': (2, 0, 1)}], in_object=lambda *a: True)
        symbols = {(2, 0): '_ENTRY'} if include_symbol else {}
        with patch.object(fdiff, 'load', return_value=(image(b'X'), image(candidate), symbols)), \
             patch.object(fdiff.prepare, 'Project', return_value=project), \
             patch.object(wholedll, 'Generator'), \
             patch.object(Path, 'read_text', return_value='{"entry": [2, 0]}'), \
             patch.object(fdiff.sys, 'argv', ['fdiff.py']), contextlib.redirect_stdout(io.StringIO()):
            return fdiff.main()

    def test_difference_fails_verification(self):
        self.assertEqual(self.run_diff(b'Y'), 1)

    def test_missing_function_fails_verification(self):
        self.assertEqual(self.run_diff(b'X', include_symbol=False), 1)

    def test_matching_function_passes(self):
        self.assertEqual(self.run_diff(b'X'), 0)


if __name__ == '__main__':
    unittest.main()
