function decodeUplink(input) {
  let highByteTmp = input.bytes[0] << 8
  let lowByteTmp = input.bytes[1]

  let value = highByteTmp & lowByteTmp

  return {
    data: {
      temperature: value
    },
    warnings: [],
    errors: []
  };
}