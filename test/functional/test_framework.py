# Poysa Cryptocurrency Testing Framework

import subprocess
import json
import sys
import time

class PoysaTestFramework:
    def __init__(self):
        self.nodes = []
        self.passed = 0
        self.failed = 0
    
    def start_node(self, port=8333, testnet=False):
        """Start a Poysa daemon node"""
        args = ["poysad", f"--rpcport={port}"]
        if testnet:
            args.append("--testnet")
        
        try:
            node = subprocess.Popen(args, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            self.nodes.append(node)
            time.sleep(2)  # Wait for node to start
            return True
        except Exception as e:
            print(f"Failed to start node: {e}")
            return False
    
    def stop_nodes(self):
        """Stop all running nodes"""
        for node in self.nodes:
            node.terminate()
            node.wait()
        self.nodes = []
    
    def run_rpc(self, method, *args, port=8332):
        """Execute an RPC command"""
        try:
            cmd = ["poysa-cli", f"--rpcport={port}", method] + list(args)
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=5)
            if result.returncode == 0:
                try:
                    return json.loads(result.stdout)
                except:
                    return result.stdout.strip()
            else:
                print(f"RPC error: {result.stderr}")
                return None
        except Exception as e:
            print(f"RPC call failed: {e}")
            return None
    
    def assert_equal(self, a, b, message=""):
        """Assert two values are equal"""
        if a == b:
            self.passed += 1
            print(f"✓ PASS: {message}")
            return True
        else:
            self.failed += 1
            print(f"✗ FAIL: {message} (expected {b}, got {a})")
            return False
    
    def assert_greater_than(self, a, b, message=""):
        """Assert a > b"""
        if a > b:
            self.passed += 1
            print(f"✓ PASS: {message}")
            return True
        else:
            self.failed += 1
            print(f"✗ FAIL: {message}")
            return False
    
    def print_summary(self):
        """Print test summary"""
        total = self.passed + self.failed
        print(f"\n{'='*50}")
        print(f"Test Results: {self.passed}/{total} passed")
        if self.failed > 0:
            print(f"Failures: {self.failed}")
        print(f"{'='*50}\n")
        return self.failed == 0

# Test: Basic node startup
def test_node_startup():
    print("\n" + "="*50)
    print("Test: Node Startup")
    print("="*50)
    
    framework = PoysaTestFramework()
    framework.start_node()
    
    # Give node time to initialize
    time.sleep(3)
    
    # Test RPC connection
    info = framework.run_rpc("getblockchaininfo")
    framework.assert_greater_than(info is not None, 0, "Node responding to RPC")
    
    framework.stop_nodes()
    return framework.print_summary()

# Test: Wallet creation
def test_wallet_creation():
    print("\n" + "="*50)
    print("Test: Wallet Creation")
    print("="*50)
    
    framework = PoysaTestFramework()
    framework.start_node()
    time.sleep(3)
    
    # Generate new address
    addr = framework.run_rpc("getnewaddress")
    framework.assert_equal(addr is not None, True, "Address generated")
    framework.assert_greater_than(len(str(addr)) if addr else 0, 25, "Address format valid")
    
    # Get wallet info
    wallet_info = framework.run_rpc("getwalletinfo")
    framework.assert_equal(wallet_info is not None, True, "Wallet info retrieved")
    
    framework.stop_nodes()
    return framework.print_summary()

if __name__ == "__main__":
    print("Running Poysa Test Suite...")
    
    all_passed = True
    all_passed &= test_node_startup()
    all_passed &= test_wallet_creation()
    
    if all_passed:
        print("✓ All tests passed!")
        sys.exit(0)
    else:
        print("✗ Some tests failed!")
        sys.exit(1)
