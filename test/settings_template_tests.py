"""Guard the percent-delimited AsyncWebServer template, without real settings or devices."""
import re
import unittest
from html.parser import HTMLParser
from pathlib import Path

SOURCE = Path(__file__).resolve().parents[1] / "Software/src/devboard/webserver/settings_html.cpp"


def settings_body(source):
    return source.split("#define SETTINGS_HTML_BODY", 1)[1].split("const char settings_html[]", 1)[0]


def render_body(body):
    # Literal percent must be %% or an HTML entity. A stray percent shifts all later pairs.
    def replace(match):
        name = match.group(1)
        if not name:
            return "%"
        if not re.fullmatch(r"[A-Z][A-Z0-9_]*", name):
            raise ValueError("Invalid settings template marker: " + repr(name[:80]))
        return {"SOCOBSREPORTMAX": "99.99", "SOCOBSREPORTMIN": "0.01"}.get(name, "")
    rendered = re.sub(r"%([^%]*)%", replace, body)
    # Any remaining percent was unmatched (escaped percents are not currently needed in this body).
    if "%" in rendered:
        raise ValueError("Unmatched percent in settings template")
    return rendered


class Fields(HTMLParser):
    def __init__(self):
        super().__init__(convert_charrefs=True)
        self.inputs = {}
        self.text = ""
        self.notes = []

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if tag == "input" and "name" in attrs:
            self.inputs[attrs["name"]] = attrs
        if tag == "p":
            self.notes.append(attrs)

    def handle_data(self, data):
        self.text += data


class SettingsTemplateTests(unittest.TestCase):
    def test_render_preserves_observer_and_following_settings(self):
        rendered = render_body(settings_body(SOURCE.read_text(encoding="utf-8")))
        fields = Fields()
        fields.feed(rendered)
        for name in ["CHGTAPERSTART", "CHGTAPERVFLOOR", "SOCOBSREPORTMAX", "SOCOBSREPORTMIN", "SOCOBSMAXW",
                     "SOCOBSEMPTYMV", "SOCOBSTMO", "CNTCTRL", "MQTTENABLED", "MQTTPORT"]:
            self.assertIn(name, fields.inputs)
        self.assertEqual(fields.inputs["SOCOBSREPORTMAX"]["value"], "99.99")
        self.assertEqual(fields.inputs["SOCOBSREPORTMIN"]["value"], "0.01")
        self.assertIn("Default 0.01%", fields.text)
        self.assertIn("Default 99.99%", fields.text)
        self.assertTrue(any("grid-column: 1 / -1" in note.get("style", "") for note in fields.notes))

    def test_previous_literal_percent_regression_is_rejected(self):
        body = settings_body(SOURCE.read_text(encoding="utf-8"))
        with self.assertRaises(ValueError):
            render_body(body.replace("99.99&#37;", "99.99%"))


if __name__ == "__main__":
    unittest.main()
