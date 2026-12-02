import sys
import unittest
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "uno-q-ground-station" / "linux"))
from protocol.codec import decode_heartbeat
from receiver.replay import replay
from services.node_registry import NodeRegistry

FIXTURE = ROOT / "tests" / "fixtures" / "heartbeat.synthetic.jsonl"
FRAME = bytes.fromhex("0100010000000503010001000000e80300000600e80300000203")


class CodecTests(unittest.TestCase):
    def test_golden(self):
        h = decode_heartbeat(FRAME)
        self.assertEqual((h.node_id, h.sequence, h.timestamp_ms, h.uptime_ms), (1, 1, 1000, 1000))
        self.assertEqual((h.present_sensor_count, h.registered_driver_count), (2, 3))

    def test_truncated(self):
        for length in range(len(FRAME)):
            with self.subTest(length=length), self.assertRaises(ValueError):
                decode_heartbeat(FRAME[:length])

    def test_invalid_fields(self):
        for offset, value in [(0, 2), (1, 1), (2, 0), (4, 1), (6, 4), (7, 40), (8, 2), (9, 1), (18, 5)]:
            frame = bytearray(FRAME)
            frame[offset] = value
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                decode_heartbeat(frame)

    def test_trailing_bytes(self):
        with self.assertRaises(ValueError):
            decode_heartbeat(FRAME + bytes([0]))

    def test_replay(self):
        rows = list(replay(FIXTURE))
        self.assertEqual([r["node_id"] for r in rows], [1, 2])
        self.assertTrue(all(r["source"] == "synthetic" for r in rows))


class RegistryTests(unittest.TestCase):
    def test_node_identity(self):
        registry = NodeRegistry()
        self.assertIs(registry.touch_node(1), registry.touch_node(1))
        self.assertEqual(len(registry.nodes), 1)

    def test_sensor_identity_and_detach(self):
        registry = NodeRegistry()
        a = registry.register_sensor(1, 1, "system", "v1")
        self.assertIs(a, registry.register_sensor(1, 1, "system", "v1"))
        registry.mark_sensor_detached(1, 1)
        self.assertFalse(a.online)
        self.assertFalse(a.healthy)

    def test_timeout(self):
        registry = NodeRegistry(timeout_s=3)
        with patch("services.node_registry.monotonic", return_value=10):
            registry.touch_node(1)
        with patch("services.node_registry.monotonic", return_value=14):
            self.assertFalse(registry.snapshot()[1]["online"])
