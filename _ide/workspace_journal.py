# 2026-04-01T13:00:01.678098500
import vitis

client = vitis.create_client()
client.set_workspace(path="VITIS_HLS")

comp = client.create_hls_component(name = "matrixmul",cfg_file = ["hls_config.cfg"],template = "empty_hls_component")

comp = client.get_component(name="matrixmul")
comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

