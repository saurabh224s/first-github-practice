# UriCodec: beginner to advanced

## Beginner
A URI cannot safely contain every byte literally in every component. Percent encoding represents a byte as `%` followed by two hexadecimal digits. For example, a space becomes `%20`.

## Intermediate
RFC 3986 calls letters, digits, hyphen, period, underscore, and tilde the unreserved set. UriCodec preserves these bytes and escapes the rest. A slash is escaped because this API handles a component, not a whole path. UTF-8 characters are sequences of bytes and each byte is escaped separately.

## Advanced
The encoder maps each byte to two nibbles and uses uppercase hexadecimal. The decoder validates complete triplets and both hex digits before constructing a byte. It stages decoded data in a temporary string, giving all-or-nothing output on failure. `+` is not converted to a space: that transformation belongs to `application/x-www-form-urlencoded`, not generic URI percent decoding. Percent encoding is not encryption.
