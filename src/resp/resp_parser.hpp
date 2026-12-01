#pragma once

// Week 1: the RESP (Redis protocol) parser.
// Turns raw bytes from a client into commands, e.g. "*1\r\n$4\r\nPING\r\n" -> ["PING"].
