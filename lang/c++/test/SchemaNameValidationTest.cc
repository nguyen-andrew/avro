/**
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *     https://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "avro/Schema.hh"

#include <boost/test/included/unit_test.hpp>
#include <boost/test/unit_test.hpp>

namespace avro {
namespace schemanamevalidation {

void testValidSchemaNames() {
    // Test valid schema names
    RecordSchema record1("ValidName");
    RecordSchema record2("_underscore"); 
    RecordSchema record3("name123");
    RecordSchema record4("CamelCase");
    RecordSchema record5("com.example.ValidName");
    
    EnumSchema enum1("ValidEnum");
    EnumSchema enum2("_UnderscoreEnum");
    EnumSchema enum3("Enum123");
}

void testInvalidSchemaNames() {
    // Test invalid schema names - starting with digit
    {
        BOOST_CHECK_THROW(RecordSchema record("1InvalidRecord"), Exception);
    }
    
    // Test invalid schema names - contains space  
    {
        BOOST_CHECK_THROW(RecordSchema record("Invalid Record"), Exception);
    }
    
    // Test invalid schema names - contains hyphen
    {
        BOOST_CHECK_THROW(RecordSchema record("Invalid-Record"), Exception);
    }
    
    // Test invalid qualified name with invalid simple name part
    {
        BOOST_CHECK_THROW(RecordSchema record("com.example.1Invalid"), Exception);
    }
    
    // Test empty schema name
    {
        BOOST_CHECK_THROW(RecordSchema record(""), Exception);
    }
    
    // Same tests for enum schemas
    {
        BOOST_CHECK_THROW(EnumSchema enumSchema("1InvalidEnum"), Exception);
    }
    
    {
        BOOST_CHECK_THROW(EnumSchema enumSchema("Invalid Enum"), Exception);  
    }
}

} // namespace schemanamevalidation
} // namespace avro

boost::unit_test::test_suite *
init_unit_test_suite(int /*argc*/, char * /*argv*/[]) {
    using namespace boost::unit_test;

    auto *ts = BOOST_TEST_SUITE("Avro C++ schema name validation tests");
    ts->add(BOOST_TEST_CASE(&avro::schemanamevalidation::testValidSchemaNames));
    ts->add(BOOST_TEST_CASE(&avro::schemanamevalidation::testInvalidSchemaNames));
    return ts;
}