"""Public distribution checks. Do not require the board kit or keys."""
import json
import unittest

import board


class PublicTests(unittest.TestCase):
    def test_sdk_manifest(self):
        sdk = [(path, digest) for path, digest in board.manifest('v15.inputs.sha256')
               if path.startswith('sdk/')]
        self.assertEqual(len(sdk), 4)
        for path, digest in sdk:
            board.check(board.ROOT / path, digest)

    def test_separate_bitstream(self):
        for path, digest in board.manifest('v15.inputs.sha256'):
            if path.startswith('fpga/'):
                self.assertIn(digest, (board.ROOT / 'fpga/LICENSE.md').read_text(encoding='utf-8'))
                if (board.ROOT / path).exists():
                    board.check(board.ROOT / path, digest)

    def test_font_pages(self):
        pages = json.loads((board.HERE / 'fonts/pages.json').read_text(encoding='utf-8'))
        names = {page['name'] for page in pages}
        self.assertEqual(len(names), 23)
        folder = board.ROOT / 'components/apps/kcsdr_ui/lvgl/lv_fonts'
        for page in pages:
            text = (folder / (page['name'] + '.c')).read_text(encoding='ascii')
            self.assertIn('.glyph_cnt = %d,' % len(page['chars']), text)
            self.assertEqual(''.join(sorted(set(page['chars']))), page['chars'])
            if page['link'] != 'NULL':
                self.assertIn(page['link'][1:], names)
            self.assertIn('.next_page = ' + page['link'], text)
