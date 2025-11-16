# run_daxpy.py - Example gem5 SE script for multi-threaded daxpy
# NOTE: Paths and options may need adjustment for a real gem5 environment.

import m5
from m5.objects import *

binary = "daxpy_mt.x86"  # placeholder name for the compiled Linux/x86 binary
args = ["1000000", "8", "2.5"]  # N, num_threads, scalar a

system = System()
system.clk_domain = SrcClockDomain()
system.clk_domain.clock = "2GHz"
system.clk_domain.voltage_domain = VoltageDomain()

system.mem_mode = "timing"
system.mem_ranges = [AddrRange("1GB")]
system.membus = SystemXBar()

system.cpu = [MinorCPU() for _ in range(8)]
for cpu in system.cpu:
    cpu.icache = None
    cpu.dcache = None
    cpu.createThreads()

for cpu in system.cpu:
    cpu.icache_port = system.membus.slave
    cpu.dcache_port = system.membus.slave

system.system_port = system.membus.slave

system.mem_ctrl = MemCtrl()
system.mem_ctrl.dram = DDR3_1600_8x8()
system.mem_ctrl.port = system.membus.master

# SE workload
process = Process()
process.executable = binary
process.cmd = [binary] + args

for cpu in system.cpu:
    cpu.workload = process
    cpu.createThreads()

root = Root(full_system=False, system=system)
m5.instantiate()

print("Starting simulation of multi-threaded daxpy...")
exit_event = m5.simulate()
print("Exiting @ tick {} because {}".format(m5.curTick(), exit_event.getCause()))
