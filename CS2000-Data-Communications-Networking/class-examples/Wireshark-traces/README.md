# Wireshark traces

Packet captures used in the CS2000 Wireshark labs. Every file opens in [Wireshark](https://www.wireshark.org/) (File > Open). The `.pcap` files also open in tcpdump and most other packet tools.

These are the sample traces that come with the Kurose and Ross textbook *Computer Networking: A Top-Down Approach* (8th edition, Wireshark labs v8.1), not captures I made myself. The labs ask you to capture your own traffic or, where that isn't possible, to answer the questions from these files. I keep them here so the lab answers can be checked against the same packets.

Files ending in `-1` and `-2` are two separate captures of the same lab steps.

| Folder | File | What it shows |
|---|---|---|
| Intro | `intro-wireshark-trace1.pcap` | A browser fetching a small page from gaia.cs.umass.edu, the first look at Wireshark's packet list and protocol layers |
| HTTP | `http-wireshark-trace1-1`, `trace1-2` | A basic HTTP GET and its response |
| HTTP | `http-wireshark-trace2-1`, `trace2-2` | The same page fetched twice: a conditional GET (`If-Modified-Since`) and a `304 Not Modified` reply |
| HTTP | `http-wireshark-trace3-1`, `trace3-2` | A long document returned in one HTTP response split across many TCP segments |
| HTTP | `http-wireshark-trace4-1`, `trace4-2` | A page with embedded images, each fetched with its own GET, some from a second server |
| HTTP | `http-wireshark-trace5-1`, `trace5-2` | A password-protected page: a `401 Unauthorized` reply, then a request with a Basic `Authorization` header (the shared lab login from the lab handout) |
| DNS | `dns-wireshark-trace1-1`, `trace1-2` | DNS lookups made while a browser loads a web page, followed by the HTTP traffic |
| DNS | `dns-wireshark-trace2-1`, `trace2-2` | An `nslookup` type A query for www.cs.umass.edu |
| DNS | `dns-wireshark-trace3-1`, `trace3-2` | An `nslookup -type=NS` query for umass.edu |
| TCP | `tcp-wireshark-trace1-1`, `trace1-2` | A file uploaded with an HTTP POST: the three-way handshake, sequence and ACK numbers, window size and throughput |
| IP | `ip-wireshark-trace1-1` | Traceroute probes of different sizes: TTL, ICMP Time Exceeded replies and IPv4 fragmentation |
| IP | `ip-wireshark-trace2-1` | IPv6 traffic, for the IPv6 header questions |
| NAT | `nat-inside-wireshark-trace1-1`, `nat-outside-wireshark-trace1-1` | The same HTTP request captured on the home side and the internet side of a NAT router, to compare the addresses and ports it rewrites |
| DHCP | `dhcp-wireshark-trace1-1` | A DHCP release and renew: Discover, Offer, Request and ACK |
| Ethernet | `ethernet-wireshark-trace1` | Ethernet frames and ARP requests and replies around an HTTP fetch |
| TLS | `tls-wireshark-trace1` | An HTTPS page load: the TLS handshake, then encrypted application data |

All files in a row share the `.pcapng` extension unless shown otherwise. The DNS `trace1-2`, `trace2-2` and `trace3-2` files are `.pcap`.
