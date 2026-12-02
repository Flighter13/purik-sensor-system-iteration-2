"""Draft host-only logical heartbeat codec; not an RF framing implementation."""
from dataclasses import dataclass
import struct

HEADER = struct.Struct("<BBHHBBBBIIH")
HEARTBEAT = struct.Struct("<IBB")


@dataclass(frozen=True)
class Heartbeat:
    node_id: int
    sequence: int
    timestamp_ms: int
    uptime_ms: int
    present_sensor_count: int
    registered_driver_count: int


def decode_heartbeat(frame: bytes) -> Heartbeat:
    if len(frame) < HEADER.size:
        raise ValueError("truncated header")
    major, minor, node, sensor, cls, kind, schema, flags, seq, stamp, length = HEADER.unpack_from(frame)
    if (major, minor, schema) != (1, 0, 1):
        raise ValueError("unsupported version")
    if len(frame) != HEADER.size + length:
        raise ValueError("payload length mismatch")
    if (sensor, cls, kind, flags) != (0, 5, 3, 0) or node == 0:
        raise ValueError("unsupported heartbeat envelope")
    if length != HEARTBEAT.size:
        raise ValueError("invalid heartbeat payload size")
    uptime, present, drivers = HEARTBEAT.unpack_from(frame, HEADER.size)
    return Heartbeat(node, seq, stamp, uptime, present, drivers)
