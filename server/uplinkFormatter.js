function decodeUplink(input) {
  let temperature = input.bytes[0];
  let moisture = input.bytes[1];

  let highByteFlow = input.bytes[2] << 8;
  let lowByteFlow = input.bytes[3];
  let flow = highByteFlow + lowByteFlow;

  return {
    data: {
      "665486dd96a6830008ff9402": temperature,
      "66548f5096a68300080e90c5": moisture,
      "66548e7c96a68300080d14f9": flow,
    },
    warnings: [],
    errors: [],
  };
}
