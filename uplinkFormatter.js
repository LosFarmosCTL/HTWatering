function decodeUplink(input) {
  let highByteTmp = input.bytes[0] << 8
  let lowByteTmp = input.bytes[1]

  let highBytePressure = input.bytes[2] << 8
  let lowBytePressure = input.bytes[3]

  let humidity = input.bytes[4]
  let temperature = highByteTmp + lowByteTmp
  let pressure = highBytePressure + lowBytePressure

  return {
    data: {
      "665486dd96a6830008ff9402": temperature,
      "66548f5096a68300080e90c5": pressure,
      "66548e7c96a68300080d14f9": humidity
    },
    warnings: [],
    errors: []
  };
}