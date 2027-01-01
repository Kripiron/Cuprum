import json
import socket
import subprocess
from dataclasses import dataclass
from enum import IntEnum
from pathlib import Path
from string import Template
from tempfile import mkdtemp
from typing import Any


def ipv6_available() -> bool:
    """
    True, если ядро ОС имеет IPv6-маршрут в интернет.
    """
    if not socket.has_ipv6:
        return False

    try:
        probe = socket.socket(socket.AF_INET6, socket.SOCK_DGRAM)
    except OSError:
        return False

    try:
        probe.connect(("2001:4860:4860::8888", 53))
        return True
    except OSError:
        return False
    finally:
        probe.close()


def _force_ipv4_getaddrinfo() -> None:
    """Патч на весь процесс: getaddrinfo() будет возвращать только A-записи."""
    _orig = socket.getaddrinfo

    def _ipv4_only(host, port, family=0, type=0, proto=0, flags=0):
        return _orig(host, port, socket.AF_INET, type, proto, flags)

    socket.getaddrinfo = _ipv4_only


if not ipv6_available():
    _force_ipv4_getaddrinfo()
    print("Using IPv4 forced.")

import requests

BASE_URL: str = "https://piston-data.mojang.com/v1/objects/20079a472e74225dc17f924ae69eb7710b372f58/server.jar"


WORK_DIR: Path = Path(mkdtemp(prefix="cuprum_core"))
TARGET_DIR: Path = Path.cwd()

GEN_TEMPLATE: Template = Template("""
//! Auto-generated protocol module. Do not edit.
export module cuprum.protocol:generated;

import std;
namespace Cuprum::Generated::Protocol {
${generated_code}
} // namespace Cuprum::Generated::Protocol
""")


class IdentifierError(RuntimeError):
    pass


class Identifier:
    namespace: str
    path: str

    def __init__(self, identifier: str):
        if identifier.find(":") == -1:
            raise IdentifierError("Is not identifier.")
        (self.namespace, self.path) = identifier.split(":")


class PacketType(IntEnum):
    Clientbound = 0
    Serverbound = 1


class PacketStage(IntEnum):
    Handshake = 0
    Status = 1
    Login = 2
    Play = 3
    Status = 4
    Other = 5


@dataclass
class Packet:
    packet_id: int
    identifier: Identifier
    stage: PacketStage
    type: tuple[PacketType] | tuple[PacketType, PacketType]


def download_server(url: str = BASE_URL):
    if (WORK_DIR / "server.jar").exists():
        return

    resp: requests.Response

    try:
        resp = requests.get(url)
    except requests.RequestConnectionError:
        _force_ipv4_getaddrinfo()
        print("Try IPv4")
        resp = requests.get(url)

    if resp.ok:
        server_file: Path = WORK_DIR / "server.jar"
        with server_file.open("wb+") as f:
            f.write(resp.content)


def generate_data():
    server_file = WORK_DIR / "server.jar"

    f = open("mojang_data_generator_errors.log", "w+")
    subprocess.call(
        [
            "java",
            "-DbundlerMainClass=net.minecraft.data.Main",
            "-jar",
            server_file,
            "--all",
        ],
        cwd=WORK_DIR,
        stderr=f,
    )
    f.close()


def parse(path_to_reports_dir: Path | str = Path("generated/reports")) -> list[Packet]:
    path_: Path = WORK_DIR / path_to_reports_dir
    res: list[Packet] = None

    if not path_.exists():
        raise RuntimeError(f"Path not found: {path_}")

    packets_json_file_: Path = path_ / "packets.json"

    if not packets_json_file_.exists():
        raise RuntimeError(f"File not found: {path_}")

    packets_json_data_: dict[Any, Any]
    with packets_json_file_.open() as f:
        packets_json_data_ = json.load(f)

    for packet_stage, side in packets_json_data_.items():
        if side["clientbound"]:
            for identificator in side["clientbound"]:
                res.append(
                    Packet(
                        packet_id=side["clientbound"][identificator]["id"],
                        stage=PacketStage(packet_stage),
                        identifier=Identifier(identificator),
                        type=(PacketType.Clientbound),
                    )
                )
        if side["serverbound"]:
            for identificator in side["serverbound"]:
                res.append(
                    Packet(
                        packet_id=side["serverbound"][identificator]["id"],
                        stage=PacketStage(packet_stage),
                        identifier=Identifier(identificator),
                        type=(PacketType.Serverbound),
                    )
                )

    return res


def gen_module(
    packets: list[Packet], path_to_module: Path | str = Path("protocol_generated.ixx")
):
    pass


def main():
    download_server()
    generate_data()
    packets = parse()
    gen_module(packets)


if __name__ == "__main__":
    main()
