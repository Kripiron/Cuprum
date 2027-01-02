#!/bin/env python3
import json
import socket
import subprocess
from dataclasses import dataclass
from enum import IntEnum, StrEnum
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
export namespace Cuprum::Protocol::Generated {
${generated_code}
} // namespace Cuprum::Protocol::Generated
""")


class IdentifierError(RuntimeError):
    pass


class IdentifierPath:
    namespaces: list[str] | None
    item: str

    def __init__(self, path: str):
        if path.find("/") == -1:
            self.namespaces = None
            self.item = path
            return
        splitted_ = path.split("/")
        self.namespaces = splitted_[:-1]
        self.item = splitted_[-1]

    def __iter__(self):
        return iter((self.namespaces, self.item))


class Identifier:
    namespace: str
    path: IdentifierPath

    def __init__(self, identifier: str):
        if identifier.find(":") == -1:
            raise IdentifierError("Is not identifier.")
        self.namespace, self.path = (
            identifier.split(":")[0],
            IdentifierPath(identifier.split(":")[1]),
        )

    def __iter__(self):
        return iter((self.namespace, self.path))


class PacketType(IntEnum):
    Clientbound = 0
    Serverbound = 1


class PacketStage(StrEnum):
    Configuration = "configuration"
    Handshake = "handshake"
    Status = "status"
    Login = "login"
    Play = "play"


@dataclass
class Packet:
    packet_id: int
    identifier: Identifier
    stage: PacketStage
    type: PacketType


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

    print("Generating data...")

    with (
        open("mojang_data_generator_errors.log", "w+") as f_err,
        open("mojang_data_generator_output.log", "w+") as f_out,
    ):
        subprocess.call(
            [
                "java",
                "-DbundlerMainClass=net.minecraft.data.Main",
                "-jar",
                server_file,
                "--all",
            ],
            cwd=WORK_DIR,
            stderr=f_err,
            stdout=f_out,
        )

    print("Complete.")


def parse(path_to_reports_dir: Path | str = Path("generated/reports")) -> list[Packet]:
    path_: Path = WORK_DIR / path_to_reports_dir
    res: list[Packet] = []

    print("Parsing data...")

    if not path_.exists():
        raise RuntimeError(f"Path not found: {path_}")

    packets_json_file_: Path = path_ / "packets.json"

    if not packets_json_file_.exists():
        raise RuntimeError(f"File not found: {path_}")

    packets_json_data_: dict[Any, Any]
    with packets_json_file_.open() as f:
        packets_json_data_ = json.load(f)

    for packet_stage, side in packets_json_data_.items():
        try:
            side["clientbound"]
            for identificator in side["clientbound"]:
                res.append(
                    Packet(
                        packet_id=side["clientbound"][identificator]["protocol_id"],
                        stage=PacketStage(packet_stage),
                        identifier=Identifier(identificator),
                        type=(PacketType.Clientbound),
                    )
                )
        except KeyError:
            pass
        try:
            side["serverbound"]
            for identificator in side["serverbound"]:
                res.append(
                    Packet(
                        packet_id=side["serverbound"][identificator]["protocol_id"],
                        stage=PacketStage(packet_stage),
                        identifier=Identifier(identificator),
                        type=(PacketType.Serverbound),
                    )
                )
        except KeyError:
            pass

    print("Complete.")

    return res


def gen_module(
    packets: list[Packet], path_to_module: Path | str = Path("protocol_generated.ixx")
):
    module_path_ = Path(path_to_module)
    generated_code_: str = ""

    print("Generating module...")

    for packet in packets:
        id_ = packet.packet_id
        stage_ = packet.stage
        type_ = packet.type
        identifier_ = packet.identifier

        (name_, path_) = identifier_

        (spaces_, item_) = path_

        if spaces_ is None:
            generated_code_ += f"""\n
            namespace {stage_.name}::{type_.name}::{name_} {{ 
                struct {item_} {{ static constexpr std::uint32_t packet_id = {id_}; }};
            }} // namespace {stage_.name}::{type_.name}::{name_}\n
            """
        else:
            namespace_ = f"{stage_.name}::{type_.name}::{name_}::" + "::".join(spaces_)
            generated_code_ += f"""\n
            namespace {namespace_} {{ 
                struct {item_} {{ static constexpr std::uint32_t packet_id = {id_}; }};
            }} // namespace {namespace_}\n
            """

    with module_path_.open("w+") as f:
        f.write(GEN_TEMPLATE.substitute(generated_code=generated_code_))

    print("Complete.")


def main():
    download_server()
    generate_data()
    packets = parse()
    gen_module(packets)


if __name__ == "__main__":
    main()
